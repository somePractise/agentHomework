import argparse
import os

from arxml_parser import load_modules_from_paths, parse_int, get_text, iter_children


def require_module(modules, name, errors):
    if name not in modules:
        errors.append(f"Missing module: {name}")


def validate_unique(values, label, errors):
    seen = set()
    for value in values:
        if value in seen:
            errors.append(f"Duplicate {label}: {value}")
        seen.add(value)


def validate_contiguous(values, label, errors):
    if not values:
        errors.append(f"Missing {label} entries")
        return
    sorted_values = sorted(values)
    expected = list(range(sorted_values[-1] + 1))
    if sorted_values != expected:
        errors.append(f"{label} IDs must be contiguous starting at 0")


def main():
    parser = argparse.ArgumentParser(description="Validate minimal ARXML subset.")
    parser.add_argument("--input", help="Input EcuC.arxml")
    parser.add_argument("--input-dir", help="Directory with module ARXML files")
    args = parser.parse_args()

    if args.input and args.input_dir:
        parser.error("Use either --input or --input-dir, not both.")

    paths = []
    if args.input_dir:
        if not os.path.isdir(args.input_dir):
            parser.error(f"Input dir not found: {args.input_dir}")
        paths = sorted(
            os.path.join(args.input_dir, filename)
            for filename in os.listdir(args.input_dir)
            if filename.lower().endswith(".arxml")
        )
        if not paths:
            parser.error("No .arxml files found in input dir.")
    elif args.input:
        paths = [args.input]
    else:
        parser.error("Missing --input or --input-dir.")

    try:
        modules = load_modules_from_paths(paths)
    except ValueError as exc:
        print(f"ERROR: {exc}")
        raise SystemExit(1)
    errors = []

    for name in ("EcuM", "Det", "BswM", "CanSM", "ComM", "Com", "PduR", "CanIf", "CanTrcv", "Nm", "CanNm", "CanTp", "WdgIf", "WdgM", "Os", "Can", "Mcu", "Port", "Adc", "Pwm", "Dma"):
        require_module(modules, name, errors)

    com = modules.get("Com")
    if com is not None:
        signal_ids = [parse_int(sig.get("ID", "0")) for sig in iter_children(com, "SIGNALS", "SIGNAL")]
        pdu_ids = [parse_int(pdu.get("ID", "0")) for pdu in iter_children(com, "PDUS", "PDU")]
        validate_unique(signal_ids, "Com signal ID", errors)
        validate_unique(pdu_ids, "Com PDU ID", errors)
        validate_contiguous(signal_ids, "Com signal", errors)
        validate_contiguous(pdu_ids, "Com PDU", errors)

        pdu_lengths = {}
        for pdu in iter_children(com, "PDUS", "PDU"):
            pdu_lengths[parse_int(pdu.get("ID", "0"))] = parse_int(pdu.get("LENGTH", "0"))
        for sig in iter_children(com, "SIGNALS", "SIGNAL"):
            pdu_id = parse_int(sig.get("PDU-ID", "0"))
            offset = parse_int(sig.get("OFFSET", "0"))
            length = parse_int(sig.get("LENGTH", "0"))
            if pdu_id not in pdu_lengths:
                errors.append(f"Com signal references missing PDU ID: {pdu_id}")
                continue
            if offset + length > pdu_lengths[pdu_id]:
                errors.append(f"Com signal overflows PDU ID {pdu_id}")

    pdur = modules.get("PduR")
    if pdur is not None:
        route_ids = [parse_int(route.get("ID", "0")) for route in iter_children(pdur, "ROUTES", "ROUTE")]
        validate_unique(route_ids, "PduR route ID", errors)
        validate_contiguous(route_ids, "PduR route", errors)
        tp_buf_len = parse_int(get_text(pdur, "TP-BUFFER-LEN", "0"))
        if tp_buf_len <= 0:
            errors.append("PduR TP-BUFFER-LEN must be > 0")
        for route in iter_children(pdur, "ROUTES", "ROUTE"):
            layer = (route.get("UPPER-LAYER") or "COM").strip().upper()
            if layer not in ("COM", "CANNM", "CANTP"):
                errors.append(f"PduR route has invalid UPPER-LAYER: {layer or 'MISSING'}")

    canif = modules.get("CanIf")
    if canif is not None:
        canif_ids = [parse_int(pdu.get("ID", "0")) for pdu in iter_children(canif, "PDUS", "PDU")]
        validate_unique(canif_ids, "CanIf PDU ID", errors)
        validate_contiguous(canif_ids, "CanIf PDU", errors)
        tx_can_ids = []
        rx_can_ids = []
        for pdu in iter_children(canif, "PDUS", "PDU"):
            can_id = parse_int(pdu.get("CAN-ID", "0"))
            is_tx = (pdu.get("IS-TX", "true") or "true").strip().lower() in ("1", "true", "yes")
            if is_tx:
                tx_can_ids.append(can_id)
            else:
                rx_can_ids.append(can_id)
        validate_unique(tx_can_ids, "CanIf Tx CAN ID", errors)
        validate_unique(rx_can_ids, "CanIf Rx CAN ID", errors)

    canif_pdu_dirs = {}
    if canif is not None:
        for pdu in iter_children(canif, "PDUS", "PDU"):
            pid = parse_int(pdu.get("ID", "0"))
            is_tx = (pdu.get("IS-TX", "true") or "true").strip().lower() in ("1", "true", "yes")
            canif_pdu_dirs[pid] = is_tx

    cansm = modules.get("CanSM")
    if cansm is not None:
        network_count = parse_int(get_text(cansm, "NETWORK-COUNT", "1"))
        if network_count <= 0:
            errors.append("CanSM NETWORK-COUNT must be >= 1")
        controller_ids = [
            parse_int(cid) for cid in get_text(cansm, "CONTROLLER-IDS", "0").split(",") if cid.strip()
        ]
        if controller_ids and len(controller_ids) < network_count:
            errors.append("CanSM CONTROLLER-IDS count must match NETWORK-COUNT")

    cantrcv = modules.get("CanTrcv")
    if cantrcv is not None:
        trcv_ids = [parse_int(trcv.get("ID", "0")) for trcv in iter_children(cantrcv, "TRANSCEIVERS", "TRANSCEIVER")]
        validate_unique(trcv_ids, "CanTrcv transceiver ID", errors)
        validate_contiguous(trcv_ids, "CanTrcv transceiver", errors)
        if cansm is not None:
            network_count = parse_int(get_text(cansm, "NETWORK-COUNT", "1"))
            for trcv in iter_children(cantrcv, "TRANSCEIVERS", "TRANSCEIVER"):
                network_id = parse_int(trcv.get("NETWORK", "0"))
                if network_id >= network_count:
                    errors.append(f"CanTrcv transceiver references invalid network: {network_id}")
        if canif is not None:
            controller_ids = [parse_int(ctrl.get("ID", "0")) for ctrl in iter_children(canif, "CONTROLLERS", "CONTROLLER")]
            controller_set = set(controller_ids)
            for trcv in iter_children(cantrcv, "TRANSCEIVERS", "TRANSCEIVER"):
                controller_id = parse_int(trcv.get("CONTROLLER-ID", "0"))
                if controller_id not in controller_set:
                    errors.append(f"CanTrcv transceiver references invalid controller: {controller_id}")

    nm = modules.get("Nm")
    if nm is not None:
        network_count = parse_int(get_text(nm, "NETWORK-COUNT", "1"))
        if network_count <= 0:
            errors.append("Nm NETWORK-COUNT must be >= 1")

    cannm = modules.get("CanNm")
    if cannm is not None:
        net_ids = [parse_int(net.get("ID", "0")) for net in iter_children(cannm, "NETWORKS", "NETWORK")]
        if not net_ids:
            errors.append("CanNm requires at least one NETWORK")
        else:
            validate_unique(net_ids, "CanNm network ID", errors)
            validate_contiguous(net_ids, "CanNm network", errors)
        if nm is not None and net_ids:
            nm_count = parse_int(get_text(nm, "NETWORK-COUNT", "1"))
            if nm_count != (max(net_ids) + 1):
                errors.append("Nm NETWORK-COUNT must match CanNm networks")
        if canif_pdu_dirs:
            for net in iter_children(cannm, "NETWORKS", "NETWORK"):
                tx_pdu = parse_int(net.get("TX-PDU-ID", "0"))
                rx_pdu = parse_int(net.get("RX-PDU-ID", "0"))
                if tx_pdu not in canif_pdu_dirs or canif_pdu_dirs.get(tx_pdu) is False:
                    errors.append(f"CanNm TX-PDU-ID must reference a CanIf Tx PDU: {tx_pdu}")
                if rx_pdu not in canif_pdu_dirs or canif_pdu_dirs.get(rx_pdu) is True:
                    errors.append(f"CanNm RX-PDU-ID must reference a CanIf Rx PDU: {rx_pdu}")

    cantp = modules.get("CanTp")
    if cantp is not None:
        ch_ids = [parse_int(ch.get("ID", "0")) for ch in iter_children(cantp, "CHANNELS", "CHANNEL")]
        if not ch_ids:
            errors.append("CanTp requires at least one CHANNEL")
        else:
            validate_unique(ch_ids, "CanTp channel ID", errors)
            validate_contiguous(ch_ids, "CanTp channel", errors)
            for ch in iter_children(cantp, "CHANNELS", "CHANNEL"):
                tx_len = parse_int(ch.get("TX-BUFFER-LEN", "0"))
                rx_len = parse_int(ch.get("RX-BUFFER-LEN", "0"))
                if tx_len <= 0 or rx_len <= 0:
                    errors.append("CanTp channel buffer lengths must be > 0")
                n_bs = parse_int(ch.get("N-BS-MS", "0"))
                n_cr = parse_int(ch.get("N-CR-MS", "0"))
                n_cs = parse_int(ch.get("N-CS-MS", "0"))
                if n_bs <= 0 or n_cr <= 0 or n_cs <= 0:
                    errors.append("CanTp channel timeouts must be > 0")
        if canif_pdu_dirs:
            for ch in iter_children(cantp, "CHANNELS", "CHANNEL"):
                tx_pdu = parse_int(ch.get("TX-PDU-ID", "0"))
                rx_pdu = parse_int(ch.get("RX-PDU-ID", "0"))
                if tx_pdu not in canif_pdu_dirs or canif_pdu_dirs.get(tx_pdu) is False:
                    errors.append(f"CanTp TX-PDU-ID must reference a CanIf Tx PDU: {tx_pdu}")
                if rx_pdu not in canif_pdu_dirs or canif_pdu_dirs.get(rx_pdu) is True:
                    errors.append(f"CanTp RX-PDU-ID must reference a CanIf Rx PDU: {rx_pdu}")

    wdgif = modules.get("WdgIf")
    if wdgif is not None:
        device_ids = [parse_int(dev.get("ID", "0")) for dev in iter_children(wdgif, "DEVICES", "DEVICE")]
        if not device_ids:
            errors.append("WdgIf requires at least one DEVICE")
        else:
            validate_unique(device_ids, "WdgIf device ID", errors)
            validate_contiguous(device_ids, "WdgIf device", errors)

    wdgm = modules.get("WdgM")
    if wdgm is not None:
        entity_ids = [parse_int(ent.get("ID", "0")) for ent in iter_children(wdgm, "SUPERVISED-ENTITIES", "ENTITY")]
        if not entity_ids:
            errors.append("WdgM requires at least one ENTITY")
        else:
            validate_unique(entity_ids, "WdgM entity ID", errors)
            validate_contiguous(entity_ids, "WdgM entity", errors)
            for ent in iter_children(wdgm, "SUPERVISED-ENTITIES", "ENTITY"):
                min_alive = parse_int(ent.get("MIN-ALIVE", "0"))
                max_alive = parse_int(ent.get("MAX-ALIVE", "0"))
                if min_alive > max_alive:
                    errors.append("WdgM entity MIN-ALIVE must be <= MAX-ALIVE")

    bswm = modules.get("BswM")
    if bswm is not None:
        network_count = parse_int(get_text(bswm, "NETWORK-COUNT", "1"))
        rule_ids = [parse_int(rule.get("ID", "0")) for rule in iter_children(bswm, "RULES", "RULE")]
        if rule_ids:
            validate_unique(rule_ids, "BswM rule ID", errors)
            validate_contiguous(rule_ids, "BswM rule", errors)
        for rule in iter_children(bswm, "RULES", "RULE"):
            network = parse_int(rule.get("NETWORK", "0"))
            if network >= network_count:
                errors.append(f"BswM rule references invalid network: {network}")
            actions = iter_children(rule, "ACTIONS", "ACTION")
            if not actions:
                errors.append(f"BswM rule {rule.get('ID', '0')} has no actions")
            for action in actions:
                action_type = (action.get("TYPE") or "").strip().upper()
                if action_type not in ("CANSM_REQUEST_MODE", "COMM_REQUEST_MODE"):
                    errors.append(f"BswM action has invalid TYPE: {action_type or 'MISSING'}")

    if com is not None and pdur is not None:
        com_pdu_ids = {parse_int(pdu.get("ID", "0")) for pdu in iter_children(com, "PDUS", "PDU")}
        pdur_routes = list(iter_children(pdur, "ROUTES", "ROUTE"))
        for route in pdur_routes:
            layer = (route.get("UPPER-LAYER") or "COM").strip().upper()
            if layer != "COM":
                continue
            upper = parse_int(route.get("UPPER-PDU", "0"))
            if upper not in com_pdu_ids:
                errors.append(f"PduR route references missing Com PDU ID: {upper}")

    if canif is not None and pdur is not None:
        canif_pdu_ids = {parse_int(pdu.get("ID", "0")) for pdu in iter_children(canif, "PDUS", "PDU")}
        pdur_routes = list(iter_children(pdur, "ROUTES", "ROUTE"))
        for route in pdur_routes:
            lower = parse_int(route.get("LOWER-PDU", "0"))
            if lower not in canif_pdu_ids:
                errors.append(f"PduR route references missing CanIf PDU ID: {lower}")

    os_module = modules.get("Os")
    if os_module is not None:
        core_ids = [parse_int(core.get("ID", "0")) for core in iter_children(os_module, "CORES", "CORE")]
        validate_unique(core_ids, "Os core ID", errors)
        validate_contiguous(core_ids, "Os core", errors)

        tasks = []
        for core in iter_children(os_module, "CORES", "CORE"):
            core_id = parse_int(core.get("ID", "0"))
            for task in core.findall("TASK"):
                tasks.append((parse_int(task.get("ID", "0")), core_id, task.get("ENTRY")))

        if not tasks:
            for task in os_module.findall("TASK"):
                core_id = parse_int(task.get("CORE-ID", "0"))
                tasks.append((parse_int(task.get("ID", "0")), core_id, task.get("ENTRY")))

        task_ids = [task[0] for task in tasks]
        validate_unique(task_ids, "Os task ID", errors)
        validate_contiguous(task_ids, "Os task", errors)

        core_set = set(core_ids)
        for _, core_id, entry in tasks:
            if core_id not in core_set:
                errors.append(f"Os task references missing core ID: {core_id}")
            if entry is None:
                errors.append("Os task missing ENTRY attribute")

        counters = [parse_int(counter.get("ID", "0")) for counter in iter_children(os_module, "COUNTERS", "COUNTER")]
        validate_unique(counters, "Os counter ID", errors)
        validate_contiguous(counters, "Os counter", errors)

        alarms = [parse_int(alarm.get("ID", "0")) for alarm in iter_children(os_module, "ALARMS", "ALARM")]
        validate_unique(alarms, "Os alarm ID", errors)
        validate_contiguous(alarms, "Os alarm", errors)

        counter_set = set(counters)
        task_set = set(task_ids)
        for alarm in iter_children(os_module, "ALARMS", "ALARM"):
            counter_id = parse_int(alarm.get("COUNTER-ID", "0"))
            task_id = parse_int(alarm.get("TASK-ID", "0"))
            if counter_id not in counter_set:
                errors.append(f"Os alarm references missing counter ID: {counter_id}")
            if task_id not in task_set:
                errors.append(f"Os alarm references missing task ID: {task_id}")

        resources = [parse_int(res.get("ID", "0")) for res in iter_children(os_module, "RESOURCES", "RESOURCE")]
        validate_unique(resources, "Os resource ID", errors)
        validate_contiguous(resources, "Os resource", errors)

        schedule_tables = [parse_int(table.get("ID", "0")) for table in iter_children(os_module, "SCHEDULE-TABLES", "SCHEDULE-TABLE")]
        if schedule_tables:
            validate_unique(schedule_tables, "Os schedule table ID", errors)
            validate_contiguous(schedule_tables, "Os schedule table", errors)
            for table in iter_children(os_module, "SCHEDULE-TABLES", "SCHEDULE-TABLE"):
                counter_id = parse_int(table.get("COUNTER-ID", "0"))
                if counter_id not in counter_set:
                    errors.append(f"Os schedule table references missing counter ID: {counter_id}")
                for ep in table.findall("EXPIRY-POINT"):
                    task_id = parse_int(ep.get("TASK-ID", "0"))
                    if task_id not in task_set:
                        errors.append(f"Os schedule table expiry references missing task ID: {task_id}")

        isr_ids = [parse_int(isr.get("ID", "0")) for isr in iter_children(os_module, "ISRS", "ISR")]
        if isr_ids:
            validate_unique(isr_ids, "Os ISR ID", errors)
            validate_contiguous(isr_ids, "Os ISR", errors)
            for isr in iter_children(os_module, "ISRS", "ISR"):
                core_id = parse_int(isr.get("CORE-ID", "0"))
                if core_id not in core_set:
                    errors.append(f"Os ISR references missing core ID: {core_id}")
                if isr.get("ENTRY") is None:
                    errors.append("Os ISR missing ENTRY attribute")

    adc = modules.get("Adc")
    if adc is not None:
        group_ids = [parse_int(group.get("ID", "0")) for group in adc.findall("GROUP")]
        if group_ids:
            validate_unique(group_ids, "Adc group ID", errors)

    if errors:
        for err in errors:
            print(f"ERROR: {err}")
        raise SystemExit(1)

    print("ARXML validation passed.")


if __name__ == "__main__":
    main()
