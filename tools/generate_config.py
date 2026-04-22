import argparse
import os

from arxml_parser import load_modules_from_paths, parse_bool, parse_int, get_text, iter_children


def write_file(path, content):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", newline="\n") as handle:
        handle.write(content)


def macro_name(prefix, name):
    safe = []
    for ch in name:
        if ch.isalnum() or ch == "_":
            safe.append(ch)
        else:
            safe.append("_")
    safe_name = "".join(safe)
    if safe_name and safe_name[0].isdigit():
        safe_name = "_" + safe_name
    return f"{prefix}{safe_name}"


def generate_ecum(module, outdir):
    shutdown_target = get_text(module, "DEFAULT-SHUTDOWN-TARGET", "OFF").upper()
    wake_sources = get_text(module, "ENABLED-WAKEUP-SOURCES", "CAN").upper().split(",")
    default_network = parse_int(get_text(module, "DEFAULT-NETWORK", "0"))

    off_enabled = "STD_ON" if shutdown_target == "OFF" else "STD_OFF"
    reset_enabled = "STD_ON" if shutdown_target == "RESET" else "STD_OFF"

    wake_can = "STD_ON" if "CAN" in wake_sources else "STD_OFF"
    wake_power = "STD_ON" if "POWER" in wake_sources else "STD_OFF"

    header = f"""\
/**
 * @file EcuM_Cfg.h
 * @brief ECU State Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef ECUM_CFG_H
#define ECUM_CFG_H

#include "Std_Types.h"
#include "CanSM_Types.h"
#include "EcuM.h"

#define ECUM_SHUTDOWN_TARGET_OFF_ENABLED   {off_enabled}
#define ECUM_SHUTDOWN_TARGET_RESET_ENABLED {reset_enabled}

#define ECUM_WKSOURCE_CAN_ENABLED          {wake_can}
#define ECUM_WKSOURCE_POWER_ENABLED        {wake_power}

#define ECUM_DEFAULT_NETWORK               {default_network}u

extern const EcuM_ConfigType EcuM_Config;

#endif /* ECUM_CFG_H */
"""

    sources_mask = []
    if wake_can == "STD_ON":
        sources_mask.append("ECUM_WKSOURCE_CAN")
    if wake_power == "STD_ON":
        sources_mask.append("ECUM_WKSOURCE_POWER")
    mask = " | ".join(sources_mask) if sources_mask else "ECUM_WKSOURCE_NONE"

    cfile = f"""\
#include "EcuM_Cfg.h"

const EcuM_ConfigType EcuM_Config = {{
    ECUM_SHUTDOWN_TARGET_{shutdown_target},
    {mask},
    ECUM_DEFAULT_NETWORK
}};
"""

    write_file(os.path.join(outdir, "EcuM", "EcuM_Cfg.h"), header)
    write_file(os.path.join(outdir, "EcuM", "EcuM_Cfg.c"), cfile)


def generate_det(module, outdir):
    buffer_size = parse_int(get_text(module, "ERROR-BUFFER-SIZE", "100"))
    debug = parse_bool(get_text(module, "DEBUG-ENABLED", "false"))
    debug_define = "STD_ON" if debug else "STD_OFF"

    header = f"""\
/**
 * @file Det_Cfg.h
 * @brief Development Error Tracer - Configuration Header
 * @details Generated from ARXML
 */

#ifndef DET_CFG_H
#define DET_CFG_H

#include "Std_Types.h"
#include "BswM.h"

#define DET_VENDOR_ID           0x01u
#define DET_DEBUG_ENABLED       {debug_define}
#define DET_MAX_ERROR_BUFFER    {buffer_size}u

#endif /* DET_CFG_H */
"""

    write_file(os.path.join(outdir, "Det", "Det_Cfg.h"), header)


def generate_bswm(module, outdir):
    network_count = parse_int(get_text(module, "NETWORK-COUNT", "1"))
    rules = []
    for rule in iter_children(module, "RULES", "RULE"):
        def_mode = rule.get("REQUESTED-MODE")
        def_state = rule.get("CURRENT-STATE")
        mode_text = def_mode.strip().upper() if def_mode else "INVALID"
        state_text = def_state.strip().upper() if def_state else "INVALID"
        mode_map = {
            "FULL_COMMUNICATION": "BSWM_MODE_FULL_COMMUNICATION",
            "FULL": "BSWM_MODE_FULL_COMMUNICATION",
            "NO_COMMUNICATION": "BSWM_MODE_NO_COMMUNICATION",
            "NO": "BSWM_MODE_NO_COMMUNICATION",
            "SHUTDOWN": "BSWM_MODE_SHUTDOWN",
            "INVALID": "BSWM_MODE_INVALID",
        }
        state_map = {
            "FULL_COMMUNICATION": "BSWM_STATE_FULL_COMMUNICATION",
            "FULL": "BSWM_STATE_FULL_COMMUNICATION",
            "NO_COMMUNICATION": "BSWM_STATE_NO_COMMUNICATION",
            "NO": "BSWM_STATE_NO_COMMUNICATION",
            "INVALID": "BSWM_STATE_INVALID",
        }
        actions = []
        for action in iter_children(rule, "ACTIONS", "ACTION"):
            action_type = (action.get("TYPE") or "").strip().upper()
            mode_val = (action.get("MODE") or "INVALID").strip().upper()
            action_map = {
                "CANSM_REQUEST_MODE": "BSWM_ACTION_CANSM_REQUEST_MODE",
                "COMM_REQUEST_MODE": "BSWM_ACTION_COMM_REQUEST_MODE",
            }
            actions.append({
                "type": action_map.get(action_type, "BSWM_ACTION_CANSM_REQUEST_MODE"),
                "param": mode_map.get(mode_val, "BSWM_MODE_INVALID"),
            })
        rules.append({
            "id": parse_int(rule.get("ID", "0")),
            "network": parse_int(rule.get("NETWORK", "0")),
            "requested_mode": mode_map.get(mode_text, "BSWM_MODE_INVALID"),
            "current_state": state_map.get(state_text, "BSWM_STATE_INVALID"),
            "actions": actions,
        })

    rules.sort(key=lambda item: item["id"])
    max_actions_per_rule = max((len(rule["actions"]) for rule in rules), default=0)

    header = f"""\
/**
 * @file BswM_Cfg.h
 * @brief Basic Software Mode Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef BSWM_CFG_H
#define BSWM_CFG_H

#include "Std_Types.h"
#include "BswM.h"

#define BSWM_MAX_NETWORKS        {network_count}u
#define BSWM_MAX_RULES           {len(rules)}u
#define BSWM_MAX_ACTIONS_PER_RULE {max_actions_per_rule}u

extern const BswM_ConfigType BswM_Config;

#endif /* BSWM_CFG_H */
"""

    if rules:
        action_arrays = []
        action_list_entries = []
        rule_entries = []
        for idx, rule in enumerate(rules):
            actions = rule["actions"]
            action_list_name = f"BswM_Rule{idx}_Actions"
            if actions:
                action_entries = [f"    {{ {action['type']}, {action['param']} }}," for action in actions]
                action_arrays.append(
                    f"static const BswM_ActionItemType {action_list_name}[] = {{\n"
                    f"{os.linesep.join(action_entries)}\n}};\n"
                )
                action_list_entries.append(
                    f"    {{ {action_list_name}, (uint8)(sizeof({action_list_name}) / sizeof({action_list_name}[0])) }},"
                )
            else:
                action_list_entries.append("    { NULL_PTR, 0u },")
            rule_entries.append(
                f"    {{ {rule['network']}u, {rule['requested_mode']}, "
                f"{rule['current_state']}, &BswM_ActionLists[{idx}] }},"
            )

        cfile = f"""\
#include "BswM_Cfg.h"
#include "BswM.h"

{os.linesep.join(action_arrays)}

static const BswM_ActionListType BswM_ActionLists[] = {{
{os.linesep.join(action_list_entries)}
}};

static const BswM_RuleType BswM_Rules[] = {{
{os.linesep.join(rule_entries)}
}};

const BswM_ConfigType BswM_Config = {{
    BSWM_MAX_NETWORKS,
    BswM_Rules,
    (uint8)(sizeof(BswM_Rules) / sizeof(BswM_Rules[0]))
}};
"""
    else:
        cfile = f"""\
#include "BswM_Cfg.h"
#include "BswM.h"

const BswM_ConfigType BswM_Config = {{
    BSWM_MAX_NETWORKS,
    NULL_PTR,
    0u
}};
"""

    write_file(os.path.join(outdir, "BswM", "BswM_Cfg.h"), header)
    write_file(os.path.join(outdir, "BswM", "BswM_Cfg.c"), cfile)


def generate_cansm(module, outdir):
    network_count = parse_int(get_text(module, "NETWORK-COUNT", "1"))
    controller_ids = [cid.strip() for cid in get_text(module, "CONTROLLER-IDS", "0").split(",") if cid.strip()]
    busoff = parse_int(get_text(module, "BUSOFF-RECOVERY-TIME-MS", "100"))
    attempts = parse_int(get_text(module, "MAX-BUSOFF-RECOVERY-ATTEMPTS", "3"))

    controller_macros = []
    for idx, cid in enumerate(controller_ids):
        controller_macros.append(f"#define CANSM_CONTROLLER_ID_{idx}    {parse_int(cid)}u")
    controller_macro_block = "\n".join(controller_macros) if controller_macros else "#define CANSM_CONTROLLER_ID_0    0u"

    header = f"""\
/**
 * @file CanSM_Cfg.h
 * @brief CAN State Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CANSM_CFG_H
#define CANSM_CFG_H

#include "Std_Types.h"
#include "CanSM_Types.h"

#define CANSM_MAX_NETWORKS       {network_count}u
{controller_macro_block}

#define CANSM_GET_CONTROLLER_ID(network)  CANSM_CONTROLLER_ID_0
#define CANSM_BUS_OFF_RECOVERY_TIME_MS  {busoff}u
#define CANSM_MAX_BUS_OFF_RECOVERY_ATTEMPTS {attempts}u

#define CANSM_GET_NETWORK_FROM_CONTROLLER(ControllerId)  ((NetworkHandleType)0u)

extern const CanSM_ConfigType CanSM_Config;

#endif /* CANSM_CFG_H */
"""

    ids = ", ".join(f"{parse_int(cid)}u" for cid in controller_ids) or "0u"
    cfile = f"""\
#include "CanSM_Cfg.h"
#include "CanSM_Types.h"

static const uint8 CanSM_ControllerIds[] = {{ {ids} }};

const CanSM_ConfigType CanSM_Config = {{
    CANSM_MAX_NETWORKS,
    CanSM_ControllerIds,
    CANSM_BUS_OFF_RECOVERY_TIME_MS,
    CANSM_MAX_BUS_OFF_RECOVERY_ATTEMPTS
}};
"""

    write_file(os.path.join(outdir, "CanSM", "CanSM_Cfg.h"), header)
    write_file(os.path.join(outdir, "CanSM", "CanSM_Cfg.c"), cfile)


def generate_comm(module, outdir):
    network_count = parse_int(get_text(module, "NETWORK-COUNT", "1"))
    header = f"""\
/**
 * @file ComM_Cfg.h
 * @brief Communication Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef COMM_CFG_H
#define COMM_CFG_H

#include "Std_Types.h"
#include "ComM_Types.h"

#define COMM_MAX_NETWORKS {network_count}u

extern const ComM_ConfigType ComM_Config;

#endif /* COMM_CFG_H */
"""

    cfile = f"""\
#include "ComM_Cfg.h"

const ComM_ConfigType ComM_Config = {{
    COMM_MAX_NETWORKS
}};
"""
    write_file(os.path.join(outdir, "ComM", "ComM_Cfg.h"), header)
    write_file(os.path.join(outdir, "ComM", "ComM_Cfg.c"), cfile)


def generate_com(module, outdir):
    pdus = []
    for pdu in iter_children(module, "PDUS", "PDU"):
        pdus.append({
            "id": parse_int(pdu.get("ID", "0")),
            "name": pdu.get("NAME", "Pdu"),
            "length": parse_int(pdu.get("LENGTH", "8")),
            "tx_period": parse_int(pdu.get("TX-PERIOD-MS", "0")),
            "rx_deadline": parse_int(pdu.get("RX-DEADLINE-MS", "0")),
        })

    signals = []
    for sig in iter_children(module, "SIGNALS", "SIGNAL"):
        signals.append({
            "id": parse_int(sig.get("ID", "0")),
            "name": sig.get("NAME", "Signal"),
            "pdu_id": parse_int(sig.get("PDU-ID", "0")),
            "offset": parse_int(sig.get("OFFSET", "0")),
            "length": parse_int(sig.get("LENGTH", "1")),
        })

    pdus.sort(key=lambda item: item["id"])
    signals.sort(key=lambda item: item["id"])

    max_signal_len = max((s["length"] for s in signals), default=1)
    max_pdu_len = max((p["length"] for p in pdus), default=8)

    signal_macros = []
    for sig in signals:
        signal_macros.append(f"#define {macro_name('COM_SIGNAL_ID_', sig['name'])} {sig['id']}u")
    pdu_macros = []
    for pdu in pdus:
        pdu_macros.append(f"#define {macro_name('COM_PDU_ID_', pdu['name'])} {pdu['id']}u")

    header = f"""\
/**
 * @file Com_Cfg.h
 * @brief Communication - Configuration Header
 * @details Generated from ARXML
 */

#ifndef COM_CFG_H
#define COM_CFG_H

#include "Std_Types.h"
#include "Com_Types.h"

#define COM_MAX_SIGNAL_COUNT     {len(signals)}u
#define COM_MAX_SIGNAL_LENGTH    {max_signal_len}u
#define COM_MAX_PDU_LENGTH       {max_pdu_len}u
#define COM_MAX_PDU_COUNT        {len(pdus)}u

{os.linesep.join(signal_macros)}

{os.linesep.join(pdu_macros)}

extern const Com_ConfigType Com_Config;

#endif /* COM_CFG_H */
"""

    sig_entries = []
    for sig in signals:
        sig_entries.append(
            f"    {{ {sig['id']}u, {sig['pdu_id']}u, {sig['offset']}u, {sig['length']}u }},"
        )
    pdu_entries = []
    for pdu in pdus:
        pdu_entries.append(
            f"    {{ {pdu['id']}u, {pdu['length']}u, "
            f"{pdu['tx_period']}u, {pdu['rx_deadline']}u }},"
        )

    cfile = f"""\
#include "Com_Cfg.h"

static const Com_SignalConfigType Com_Signals[] = {{
{os.linesep.join(sig_entries)}
}};

static const Com_PduConfigType Com_Pdus[] = {{
{os.linesep.join(pdu_entries)}
}};

const Com_ConfigType Com_Config = {{
    Com_Signals,
    (uint8)(sizeof(Com_Signals) / sizeof(Com_Signals[0])),
    Com_Pdus,
    (uint8)(sizeof(Com_Pdus) / sizeof(Com_Pdus[0]))
}};
"""

    write_file(os.path.join(outdir, "Com", "Com_Cfg.h"), header)
    write_file(os.path.join(outdir, "Com", "Com_Cfg.c"), cfile)


def generate_pdur(module, outdir):
    routes = []
    tp_buffer_len = parse_int(get_text(module, "TP-BUFFER-LEN", "256"))
    for route in iter_children(module, "ROUTES", "ROUTE"):
        layer_text = (route.get("UPPER-LAYER") or "COM").strip().upper()
        layer_map = {
            "COM": "PDUR_UPPER_COM",
            "CANNM": "PDUR_UPPER_CANNM",
            "CANTP": "PDUR_UPPER_CANTP",
        }
        routes.append({
            "id": parse_int(route.get("ID", "0")),
            "upper": parse_int(route.get("UPPER-PDU", "0")),
            "lower": parse_int(route.get("LOWER-PDU", "0")),
            "layer": layer_map.get(layer_text, "PDUR_UPPER_COM"),
        })

    routes.sort(key=lambda item: item["id"])

    header = f"""\
/**
 * @file PduR_Cfg.h
 * @brief PDU Router - Configuration Header
 * @details Generated from ARXML
 */

#ifndef PDUR_CFG_H
#define PDUR_CFG_H

#include "Std_Types.h"
#include "PduR_Types.h"

#define PDUR_MAX_PDU_COUNT       {len(routes)}u
#define PDUR_TP_BUFFER_LENGTH    {tp_buffer_len}u

extern const PduR_ConfigType PduR_Config;

#endif /* PDUR_CFG_H */
"""

    entries = []
    for route in routes:
        entries.append(f"    {{ {route['upper']}u, {route['lower']}u, {route['layer']} }},")

    cfile = f"""\
#include "PduR_Cfg.h"

static const PduR_RoutingPathType PduR_Paths[] = {{
{os.linesep.join(entries)}
}};

const PduR_ConfigType PduR_Config = {{
    PduR_Paths,
    (uint8)(sizeof(PduR_Paths) / sizeof(PduR_Paths[0]))
}};
"""

    write_file(os.path.join(outdir, "PduR", "PduR_Cfg.h"), header)
    write_file(os.path.join(outdir, "PduR", "PduR_Cfg.c"), cfile)


def generate_canif(module, outdir):
    controllers = [parse_int(ctrl.get("ID", "0")) for ctrl in iter_children(module, "CONTROLLERS", "CONTROLLER")]
    pdus = []
    for pdu in iter_children(module, "PDUS", "PDU"):
        pdus.append({
            "id": parse_int(pdu.get("ID", "0")),
            "name": pdu.get("NAME", "Pdu"),
            "can_id": parse_int(pdu.get("CAN-ID", "0")),
            "hth": parse_int(pdu.get("HTH", "0")),
            "hrh": parse_int(pdu.get("HRH", "0")),
            "is_tx": parse_bool(pdu.get("IS-TX", "true")),
        })

    pdus.sort(key=lambda item: item["id"])

    unique_hth = sorted({p["hth"] for p in pdus})
    unique_hrh = sorted({p["hrh"] for p in pdus})

    ctrl_macros = [f"#define CANIF_CONTROLLER_ID_{idx}    {cid}u" for idx, cid in enumerate(controllers or [0])]
    hth_macros = [f"#define CANIF_HTH_{val}             {val}u" for val in unique_hth]
    hrh_macros = [f"#define CANIF_HRH_{val}             {val}u" for val in unique_hrh]
    pdu_macros = [f"#define {macro_name('CANIF_PDU_ID_', p['name'])} {p['id']}u" for p in pdus]

    header = f"""\
/**
 * @file CanIf_Cfg.h
 * @brief CAN Interface - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CANIF_CFG_H
#define CANIF_CFG_H

#include "Std_Types.h"
#include "CanIf_Types.h"

#define CANIF_MAX_CONTROLLERS    {len(controllers) or 1}u
#define CANIF_MAX_PDU_COUNT      {len(pdus)}u
#define CANIF_MAX_HW_HANDLES     {len(unique_hth) + len(unique_hrh)}u

{os.linesep.join(ctrl_macros)}

{os.linesep.join(hth_macros)}
{os.linesep.join(hrh_macros)}

{os.linesep.join(pdu_macros)}

extern const CanIf_ConfigType CanIf_Config;

#endif /* CANIF_CFG_H */
"""

    entries = []
    for pdu in pdus:
        is_tx = "1u" if pdu["is_tx"] else "0u"
        entries.append(f"    {{ {pdu['id']}u, 0x{pdu['can_id']:X}u, {pdu['hth']}u, {pdu['hrh']}u, {is_tx} }},")

    cfile = f"""\
#include "CanIf_Cfg.h"

static const CanIf_PduConfigType CanIf_Pdus[] = {{
{os.linesep.join(entries)}
}};

const CanIf_ConfigType CanIf_Config = {{
    CanIf_Pdus,
    (uint8)(sizeof(CanIf_Pdus) / sizeof(CanIf_Pdus[0]))
}};
"""

    write_file(os.path.join(outdir, "CanIf", "CanIf_Cfg.h"), header)
    write_file(os.path.join(outdir, "CanIf", "CanIf_Cfg.c"), cfile)


def generate_cantrcv(module, outdir):
    if module is None:
        return

    transceivers = []
    for trcv in iter_children(module, "TRANSCEIVERS", "TRANSCEIVER"):
        wakeup_text = (trcv.get("WAKEUP-SOURCE", "CAN") or "CAN").strip().upper()
        if wakeup_text in ("CAN", "ECUM_WKSOURCE_CAN"):
            wakeup = "ECUM_WKSOURCE_CAN"
        elif wakeup_text in ("POWER", "ECUM_WKSOURCE_POWER"):
            wakeup = "ECUM_WKSOURCE_POWER"
        else:
            wakeup = f"{parse_int(wakeup_text) if wakeup_text else 0}u"
        transceivers.append({
            "id": parse_int(trcv.get("ID", "0")),
            "controller_id": parse_int(trcv.get("CONTROLLER-ID", "0")),
            "network_id": parse_int(trcv.get("NETWORK", "0")),
            "wakeup": wakeup,
        })

    transceivers.sort(key=lambda item: item["id"])
    channel_count = max((trcv["id"] for trcv in transceivers), default=-1) + 1

    trcv_defs = [f"#define CANTRCV_TRCV_ID_{idx} {idx}u" for idx in range(channel_count)]

    header = f"""\
/**
 * @file CanTrcv_Cfg.h
 * @brief CAN Transceiver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CANTRCV_CFG_H
#define CANTRCV_CFG_H

#include "CanTrcv.h"
#include "EcuM.h"

#define CANTRCV_CHANNEL_COUNT {channel_count}u

{os.linesep.join(trcv_defs)}

extern const CanTrcv_ConfigType CanTrcv_Config;

#endif /* CANTRCV_CFG_H */
"""

    channel_entries = []
    for trcv in transceivers:
        channel_entries.append(
            f"    {{ {trcv['id']}u, {trcv['controller_id']}u, {trcv['network_id']}u, {trcv['wakeup']} }},"
        )

    cfile = f"""\
#include "CanTrcv_Cfg.h"

static const CanTrcv_ChannelConfigType CanTrcv_Channels[] = {{
{os.linesep.join(channel_entries)}
}};

const CanTrcv_ConfigType CanTrcv_Config = {{
    CanTrcv_Channels,
    (uint8)(sizeof(CanTrcv_Channels) / sizeof(CanTrcv_Channels[0]))
}};
"""

    write_file(os.path.join(outdir, "CanTrcv", "CanTrcv_Cfg.h"), header)
    write_file(os.path.join(outdir, "CanTrcv", "CanTrcv_Cfg.c"), cfile)


def generate_wdgif(module, outdir):
    if module is None:
        return

    mode_map = {
        "OFF": "WDGIF_OFF_MODE",
        "SLOW": "WDGIF_SLOW_MODE",
        "FAST": "WDGIF_FAST_MODE",
    }

    devices = []
    for dev in iter_children(module, "DEVICES", "DEVICE"):
        mode_text = (dev.get("DEFAULT-MODE") or "OFF").strip().upper()
        default_mode = mode_map.get(mode_text, "WDGIF_OFF_MODE")
        default_timeout = parse_int(dev.get("DEFAULT-TIMEOUT", "0"))
        slow_timeout = parse_int(dev.get("SLOW-TIMEOUT", "0"))
        fast_timeout = parse_int(dev.get("FAST-TIMEOUT", "0"))

        if slow_timeout == 0:
            slow_timeout = default_timeout
        if fast_timeout == 0:
            fast_timeout = default_timeout
        if default_timeout == 0:
            default_timeout = slow_timeout if slow_timeout != 0 else fast_timeout

        devices.append({
            "id": parse_int(dev.get("ID", "0")),
            "name": dev.get("NAME", f"Device{len(devices)}"),
            "default_mode": default_mode,
            "default_timeout": default_timeout,
            "slow_timeout": slow_timeout,
            "fast_timeout": fast_timeout,
        })

    if not devices:
        devices.append({
            "id": 0,
            "name": "Device0",
            "default_mode": "WDGIF_OFF_MODE",
            "default_timeout": 100,
            "slow_timeout": 200,
            "fast_timeout": 50,
        })

    devices.sort(key=lambda item: item["id"])
    device_count = max((dev["id"] for dev in devices), default=-1) + 1

    device_defs = [f"#define WDGIF_DEVICE_ID_{idx} {idx}u" for idx in range(device_count)]

    header = f"""\
/**
 * @file WdgIf_Cfg.h
 * @brief Watchdog Interface - Configuration Header
 * @details Generated from ARXML
 */

#ifndef WDGIF_CFG_H
#define WDGIF_CFG_H

#include "WdgIf.h"

#define WDGIF_DEVICE_COUNT {device_count}u

{os.linesep.join(device_defs)}

extern const WdgIf_ConfigType WdgIf_Config;

#endif /* WDGIF_CFG_H */
"""

    device_entries = []
    for dev in devices:
        device_entries.append(
            f"    {{ {dev['id']}u, {dev['default_mode']}, {dev['default_timeout']}u, "
            f"{dev['slow_timeout']}u, {dev['fast_timeout']}u }},"
        )

    cfile = f"""\
#include "WdgIf_Cfg.h"

static const WdgIf_DeviceConfigType WdgIf_Devices[] = {{
{os.linesep.join(device_entries)}
}};

const WdgIf_ConfigType WdgIf_Config = {{
    WdgIf_Devices,
    (uint8)(sizeof(WdgIf_Devices) / sizeof(WdgIf_Devices[0]))
}};
"""

    write_file(os.path.join(outdir, "WdgIf", "WdgIf_Cfg.h"), header)
    write_file(os.path.join(outdir, "WdgIf", "WdgIf_Cfg.c"), cfile)


def generate_wdgm(module, outdir):
    if module is None:
        return

    mode_map = {
        "OFF": "WDGM_MODE_OFF",
        "SLOW": "WDGM_MODE_SLOW",
        "FAST": "WDGM_MODE_FAST",
    }

    default_mode_text = (get_text(module, "DEFAULT-MODE", "SLOW") or "SLOW").strip().upper()
    default_mode = mode_map.get(default_mode_text, "WDGM_MODE_SLOW")
    slow_timeout = parse_int(get_text(module, "TRIGGER-TIMEOUT-SLOW", "200"))
    fast_timeout = parse_int(get_text(module, "TRIGGER-TIMEOUT-FAST", "50"))

    entities = []
    for ent in iter_children(module, "SUPERVISED-ENTITIES", "ENTITY"):
        entities.append({
            "id": parse_int(ent.get("ID", "0")),
            "name": ent.get("NAME", f"Entity{len(entities)}"),
            "min_alive": parse_int(ent.get("MIN-ALIVE", "0")),
            "max_alive": parse_int(ent.get("MAX-ALIVE", "0")),
        })

    if not entities:
        entities.append({"id": 0, "name": "Entity0", "min_alive": 0, "max_alive": 255})

    entities.sort(key=lambda item: item["id"])
    entity_count = max((ent["id"] for ent in entities), default=-1) + 1

    entity_defs = []
    for ent in entities:
        entity_defs.append(f"#define {macro_name('WDGM_SEID_', ent['name'])} {ent['id']}u")

    header = f"""\
/**
 * @file WdgM_Cfg.h
 * @brief Watchdog Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef WDGM_CFG_H
#define WDGM_CFG_H

#include "WdgM.h"

#define WDGM_SUPERVISED_ENTITY_COUNT {entity_count}u

#define WDGM_DEFAULT_MODE {default_mode}
#define WDGM_TRIGGER_TIMEOUT_SLOW {slow_timeout}u
#define WDGM_TRIGGER_TIMEOUT_FAST {fast_timeout}u

{os.linesep.join(entity_defs)}

extern const WdgM_ConfigType WdgM_Config;

#endif /* WDGM_CFG_H */
"""

    entity_entries = []
    for ent in entities:
        entity_entries.append(
            f"    {{ {ent['id']}u, {ent['min_alive']}u, {ent['max_alive']}u }},"
        )

    cfile = f"""\
#include "WdgM_Cfg.h"

static const WdgM_EntityConfigType WdgM_Entities[] = {{
{os.linesep.join(entity_entries)}
}};

const WdgM_ConfigType WdgM_Config = {{
    {default_mode},
    {slow_timeout}u,
    {fast_timeout}u,
    WdgM_Entities,
    (uint8)(sizeof(WdgM_Entities) / sizeof(WdgM_Entities[0]))
}};
"""

    write_file(os.path.join(outdir, "WdgM", "WdgM_Cfg.h"), header)
    write_file(os.path.join(outdir, "WdgM", "WdgM_Cfg.c"), cfile)


def generate_nm(module, outdir):
    if module is None:
        return

    network_count = parse_int(get_text(module, "NETWORK-COUNT", "1"))

    header = f"""\
/**
 * @file Nm_Cfg.h
 * @brief Network Management - Configuration Header
 * @details Generated from ARXML
 */

#ifndef NM_CFG_H
#define NM_CFG_H

#include "Nm.h"

#define NM_MAX_NETWORKS {network_count}u

extern const Nm_ConfigType Nm_Config;

#endif /* NM_CFG_H */
"""

    cfile = f"""\
#include "Nm_Cfg.h"

const Nm_ConfigType Nm_Config = {{
    NM_MAX_NETWORKS
}};
"""

    write_file(os.path.join(outdir, "Nm", "Nm_Cfg.h"), header)
    write_file(os.path.join(outdir, "Nm", "Nm_Cfg.c"), cfile)


def generate_cannm(module, outdir):
    if module is None:
        return

    networks = []
    for net in iter_children(module, "NETWORKS", "NETWORK"):
        networks.append({
            "id": parse_int(net.get("ID", "0")),
            "node_id": parse_int(net.get("NODE-ID", "1")),
            "tx_pdu": parse_int(net.get("TX-PDU-ID", "65535")),
            "rx_pdu": parse_int(net.get("RX-PDU-ID", "65535")),
            "msg_cycle": parse_int(net.get("MSG-CYCLE-MS", "100")),
            "timeout": parse_int(net.get("TIMEOUT-MS", "500")),
            "wait_sleep": parse_int(net.get("WAIT-BUS-SLEEP-MS", "1000")),
            "repeat_message": parse_int(net.get("REPEAT-MESSAGE-MS", "300")),
        })

    if not networks:
        networks.append({
            "id": 0,
            "node_id": 1,
            "tx_pdu": 65535,
            "rx_pdu": 65535,
            "msg_cycle": 100,
            "timeout": 500,
            "wait_sleep": 1000,
            "repeat_message": 300,
        })

    networks.sort(key=lambda item: item["id"])
    network_count = max((net["id"] for net in networks), default=-1) + 1

    net_defs = [f"#define CANNM_NETWORK_ID_{idx} {idx}u" for idx in range(network_count)]

    header = f"""\
/**
 * @file CanNm_Cfg.h
 * @brief CAN Network Management - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CANNM_CFG_H
#define CANNM_CFG_H

#include "CanNm.h"

#define CANNM_NETWORK_COUNT {network_count}u
#define CANNM_INVALID_PDU_ID 0xFFFFu

{os.linesep.join(net_defs)}

extern const CanNm_ConfigType CanNm_Config;

#endif /* CANNM_CFG_H */
"""

    entries = []
    for net in networks:
        entries.append(
            f"    {{ {net['id']}u, {net['node_id']}u, {net['tx_pdu']}u, {net['rx_pdu']}u, "
            f"{net['msg_cycle']}u, {net['timeout']}u, {net['wait_sleep']}u, {net['repeat_message']}u }},"
        )

    cfile = f"""\
#include "CanNm_Cfg.h"

static const CanNm_NetworkConfigType CanNm_Networks[] = {{
{os.linesep.join(entries)}
}};

const CanNm_ConfigType CanNm_Config = {{
    CanNm_Networks,
    (uint8)(sizeof(CanNm_Networks) / sizeof(CanNm_Networks[0]))
}};
"""

    write_file(os.path.join(outdir, "CanNm", "CanNm_Cfg.h"), header)
    write_file(os.path.join(outdir, "CanNm", "CanNm_Cfg.c"), cfile)


def generate_cantp(module, outdir):
    if module is None:
        return

    channels = []
    for ch in iter_children(module, "CHANNELS", "CHANNEL"):
        channels.append({
            "id": parse_int(ch.get("ID", "0")),
            "tx_pdu": parse_int(ch.get("TX-PDU-ID", "65535")),
            "rx_pdu": parse_int(ch.get("RX-PDU-ID", "65535")),
            "tx_len": parse_int(ch.get("TX-BUFFER-LEN", "256")),
            "rx_len": parse_int(ch.get("RX-BUFFER-LEN", "256")),
            "block_size": parse_int(ch.get("BLOCK-SIZE", "8")),
            "stmin": parse_int(ch.get("STMIN", "10")),
            "n_bs": parse_int(ch.get("N-BS-MS", "1000")),
            "n_cr": parse_int(ch.get("N-CR-MS", "1000")),
            "n_cs": parse_int(ch.get("N-CS-MS", "1000")),
            "n_as": parse_int(ch.get("N-AS-MS", "1000")),
            "n_ar": parse_int(ch.get("N-AR-MS", "1000")),
        })

    if not channels:
        channels.append({
            "id": 0,
            "tx_pdu": 65535,
            "rx_pdu": 65535,
            "tx_len": 256,
            "rx_len": 256,
            "block_size": 8,
            "stmin": 10,
            "n_bs": 1000,
            "n_cr": 1000,
            "n_cs": 1000,
            "n_as": 1000,
            "n_ar": 1000,
        })

    channels.sort(key=lambda item: item["id"])
    channel_count = max((ch["id"] for ch in channels), default=-1) + 1

    ch_defs = [f"#define CANTP_CHANNEL_ID_{idx} {idx}u" for idx in range(channel_count)]

    header = f"""\
/**
 * @file CanTp_Cfg.h
 * @brief CAN Transport Protocol - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CANTP_CFG_H
#define CANTP_CFG_H

#include "CanTp.h"

#define CANTP_CHANNEL_COUNT {channel_count}u
#define CANTP_INVALID_PDU_ID 0xFFFFu

{os.linesep.join(ch_defs)}

extern const CanTp_ConfigType CanTp_Config;

#endif /* CANTP_CFG_H */
"""

    buffer_defs = []
    channel_entries = []
    for ch in channels:
        tx_name = f"CanTp_TxBuffer_{ch['id']}"
        rx_name = f"CanTp_RxBuffer_{ch['id']}"
        buffer_defs.append(f"static uint8 {tx_name}[{ch['tx_len']}u];")
        buffer_defs.append(f"static uint8 {rx_name}[{ch['rx_len']}u];")
        channel_entries.append(
            f"    {{ {ch['id']}u, {ch['tx_pdu']}u, {ch['rx_pdu']}u, "
            f"{tx_name}, {ch['tx_len']}u, {rx_name}, {ch['rx_len']}u, "
            f"{ch['block_size']}u, {ch['stmin']}u, "
            f"{ch['n_bs']}u, {ch['n_cr']}u, {ch['n_cs']}u, "
            f"{ch['n_as']}u, {ch['n_ar']}u }},"
        )

    cfile = f"""\
#include "CanTp_Cfg.h"

{os.linesep.join(buffer_defs)}

static const CanTp_ChannelConfigType CanTp_Channels[] = {{
{os.linesep.join(channel_entries)}
}};

const CanTp_ConfigType CanTp_Config = {{
    CanTp_Channels,
    (uint8)(sizeof(CanTp_Channels) / sizeof(CanTp_Channels[0]))
}};
"""

    write_file(os.path.join(outdir, "CanTp", "CanTp_Cfg.h"), header)
    write_file(os.path.join(outdir, "CanTp", "CanTp_Cfg.c"), cfile)


def generate_can(module, outdir):
    controllers = []
    for ctrl in iter_children(module, "CONTROLLERS", "CONTROLLER"):
        controllers.append({
            "id": parse_int(ctrl.get("ID", "0")),
            "baud": parse_int(ctrl.get("BAUDRATE", "500000")),
            "sample": parse_int(ctrl.get("SAMPLEPOINT", "875")),
            "sjw": parse_int(ctrl.get("SJW", "1")),
            "prop": parse_int(ctrl.get("PROPSEG", "2")),
            "ps1": parse_int(ctrl.get("PHASESEG1", "5")),
            "ps2": parse_int(ctrl.get("PHASESEG2", "2")),
            "prescaler": parse_int(ctrl.get("PRESCALER", "0")),
            "fd": parse_bool(ctrl.get("FD", "false")),
            "brs": parse_bool(ctrl.get("BRS", "false")),
            "data_baud": parse_int(ctrl.get("DATA-BAUDRATE", "2000000")),
            "data_sample": parse_int(ctrl.get("DATA-SAMPLEPOINT", "800")),
            "data_sjw": parse_int(ctrl.get("DATA-SJW", "1")),
            "data_prop": parse_int(ctrl.get("DATA-PROPSEG", "1")),
            "data_ps1": parse_int(ctrl.get("DATA-PHASESEG1", "4")),
            "data_ps2": parse_int(ctrl.get("DATA-PHASESEG2", "3")),
            "data_prescaler": parse_int(ctrl.get("DATA-PRESCALER", "0")),
        })

    header = f"""\
/**
 * @file Can_Cfg.h
 * @brief CAN Driver - Configuration Header
 * @details Generated from ARXML. R24-11: uses Can_Arch.h types (nested
 *          Can_BitTimingType for Nominal + Data) rather than the pre-R24-11
 *          flat Can_ControllerConfigType from the legacy mcal/TC3xx/Can/Can.h.
 */

#ifndef CAN_CFG_H
#define CAN_CFG_H

#include "Std_Types.h"
/* R24-11: Can_ConfigType + Can_ControllerConfigType come from the MCAL seam.
 * Do NOT switch this back to "Can.h": that header defines a flat
 * Can_ControllerConfigType that is bit-incompatible with Can_Arch.h, and
 * pulling both into the same TU triggers a hard redefinition error. */
#include "Can_Arch.h"

/* CAN_VENDOR_ID is defined in Can_Arch.h (R24-11 MCAL seam). Redefining it
 * here would produce a duplicate-macro warning on strict build settings. */
#define CAN_MAX_CONTROLLERS     {len(controllers) or 1}u
#define CAN_MAX_MO_PER_CONTROLLER 32u
#define CAN_MAX_HW_HANDLES      64u

#define CAN_DEFAULT_BAUDRATE     500000u
#define CAN_DEFAULT_SAMPLE_POINT 875u
#define CAN_DEFAULT_DATA_BAUDRATE 2000000u
#define CAN_DEFAULT_DATA_SAMPLE_POINT 800u

#define CAN_CONTROLLER_0_ID      0u
#define CAN_CONTROLLER_0_BAUDRATE CAN_DEFAULT_BAUDRATE

extern const Can_ConfigType Can_Config;

#endif /* CAN_CFG_H */
"""

    # R24-11 Can_ControllerConfigType is nested:
    #   { ControllerId, Nominal{BaudRate kbps, Prescaler, PropSeg, PhaseSeg1,
    #     PhaseSeg2, SyncJumpWidth}, Data{...}, CanFdEnabled, CanFdBitRateSwitch }
    # The ARXML feeds baud in bps (e.g. 500000); R24-11 BaudRate is uint16 kbps.
    entries = []
    for ctrl in controllers:
        fd = "TRUE" if ctrl["fd"] else "FALSE"
        brs = "TRUE" if ctrl["brs"] else "FALSE"
        nominal_kbps = (ctrl["baud"] + 500) // 1000      # bps -> kbps rounded
        data_kbps    = (ctrl["data_baud"] + 500) // 1000
        entries.append(
            f"    {{\n"
            f"        .ControllerId = {ctrl['id']}u,\n"
            f"        .Nominal = {{\n"
            f"            .BaudRate      = {nominal_kbps}u,\n"
            f"            .Prescaler     = {ctrl['prescaler']}u,\n"
            f"            .PropSeg       = {ctrl['prop']}u,\n"
            f"            .PhaseSeg1     = {ctrl['ps1']}u,\n"
            f"            .PhaseSeg2     = {ctrl['ps2']}u,\n"
            f"            .SyncJumpWidth = {ctrl['sjw']}u,\n"
            f"        }},\n"
            f"        .Data = {{\n"
            f"            .BaudRate      = {data_kbps}u,\n"
            f"            .Prescaler     = {ctrl['data_prescaler']}u,\n"
            f"            .PropSeg       = {ctrl['data_prop']}u,\n"
            f"            .PhaseSeg1     = {ctrl['data_ps1']}u,\n"
            f"            .PhaseSeg2     = {ctrl['data_ps2']}u,\n"
            f"            .SyncJumpWidth = {ctrl['data_sjw']}u,\n"
            f"        }},\n"
            f"        .CanFdEnabled       = {fd},\n"
            f"        .CanFdBitRateSwitch = {brs},\n"
            f"    }},"
        )

    cfile = f"""\
#include "Can_Cfg.h"
#include "Can_Arch.h"

/* R24-11 Can_ControllerConfigType (nested Nominal/Data bit-timing). The old
 * pre-R24-11 flat structure is NOT emitted here - Phase 3 migrated the MCAL
 * to Can_Arch.h. BaudRate is uint16 in kbps; the ARXML bps value is divided
 * by 1000 above to fit the narrower type. */
static const Can_ControllerConfigType Can_Controllers[] = {{
{os.linesep.join(entries)}
}};

const Can_ConfigType Can_Config = {{
    .ControllerConfig = Can_Controllers,
    .ControllerCount  = (uint8)(sizeof(Can_Controllers) / sizeof(Can_Controllers[0]))
}};
"""
    write_file(os.path.join(outdir, "Can", "Can_Cfg.h"), header)
    write_file(os.path.join(outdir, "Can", "Can_Cfg.c"), cfile)


def generate_mcu(module, outdir):
    # R24-11 Mcu_ClockSettingConfigType is a named triple (PllFreqHz,
    # CanClockHz, PeriphClockHz) rather than the pre-R24-11 flat pair
    # (ClockSource, ClockFrequency). We extract the three frequencies by
    # SOURCE tag from the ARXML and fall back to TC377 defaults (matching
    # mcal/TC3xx/Mcu/Mcu_iLLD_Adapter.c: fPLL=300 MHz, fCAN=80 MHz, fSPB=75 MHz)
    # when a given clock is absent from the ARXML.
    pll_hz    = 300000000
    can_hz    =  80000000
    periph_hz =  75000000
    for clk in iter_children(module, "CLOCKS", "CLOCK"):
        src  = (clk.get("SOURCE", "") or "").upper()
        freq = parse_int(clk.get("FREQUENCY", "0"))
        if freq <= 0:
            continue
        if src in ("FPLL", "PLL"):
            pll_hz = freq
        elif src in ("FCAN", "CAN"):
            can_hz = freq
        elif src in ("FSPB", "SPB", "FPERIPH", "PERIPH"):
            periph_hz = freq
        # FOSC / FBACK are informational only for the iLLD adapter and are
        # not part of the R24-11 Mcu_ClockSettingConfigType contract.

    header = f"""\
/**
 * @file Mcu_Cfg.h
 * @brief Microcontroller Driver - Configuration Header
 * @details Generated from ARXML. R24-11: uses Mcu_Arch.h's nested
 *          Mcu_ClockSettingConfigType (PllFreqHz, CanClockHz, PeriphClockHz),
 *          not the pre-R24-11 flat Mcu_ClockConfigType (ClockSource, Freq).
 */

#ifndef MCU_CFG_H
#define MCU_CFG_H

#include "Std_Types.h"
/* R24-11: Mcu_ConfigType + Mcu_ClockSettingConfigType come from the MCAL seam.
 * Do NOT switch this back to "Mcu.h": that header defines a flat
 * Mcu_ClockConfigType which is bit-incompatible with the Arch.h layout. */
#include "Mcu_Arch.h"

/* MCU_VENDOR_ID is defined in Mcu_Arch.h (R24-11 MCAL seam). Redefining
 * it here would produce a duplicate-macro warning. */
#define MCU_MAX_CLOCK_SETTINGS     1u

extern const Mcu_ConfigType Mcu_Config;

#endif /* MCU_CFG_H */
"""

    cfile = f"""\
#include "Mcu_Cfg.h"
#include "Mcu_Arch.h"

/* R24-11 Mcu_ClockSettingConfigType. The ARXML feeds individual clock
 * frequencies by SOURCE tag (FPLL/FCAN/FSPB); those are grouped here into
 * one ClockSetting consumed by Mcu_InitClock + Mcu_DistributePllClock.
 * Values match the iLLD adapter clock plan for TC377. */
static const Mcu_ClockSettingConfigType Mcu_ClockSettings[] = {{
    {{
        .PllFreqHz     = {pll_hz}u,
        .CanClockHz    = {can_hz}u,
        .PeriphClockHz = {periph_hz}u,
    }},
}};

const Mcu_ConfigType Mcu_Config = {{
    .ClockSettingConfig  = Mcu_ClockSettings,
    .ClockSettingCount   = (uint8)(sizeof(Mcu_ClockSettings) / sizeof(Mcu_ClockSettings[0])),
    .DefaultClockSetting = 0u,
}};
"""
    write_file(os.path.join(outdir, "Mcu", "Mcu_Cfg.h"), header)
    write_file(os.path.join(outdir, "Mcu", "Mcu_Cfg.c"), cfile)


def generate_port(module, outdir):
    pins = []
    for pin in iter_children(module, "PINS", "PIN"):
        pins.append({
            "port": parse_int(pin.get("PORT", "0")),
            "pin": parse_int(pin.get("PIN", "0")),
            "mode": pin.get("MODE", "GPIO"),
            "direction": pin.get("DIRECTION", "IN"),
            "level": pin.get("LEVEL", "LOW"),
            "pullup": parse_bool(pin.get("PULLUP", "false")),
            "pulldown": parse_bool(pin.get("PULLDOWN", "false")),
        })

    mode_map = {
        "CAN": "PORT_PIN_MODE_CAN",
        "GPIO": "PORT_PIN_MODE_GPIO",
        "ALT1": "PORT_PIN_MODE_ALT1",
        "ALT2": "PORT_PIN_MODE_ALT2",
        "ALT3": "PORT_PIN_MODE_ALT3",
        "ANALOG": "PORT_PIN_MODE_ANALOG",
        "PWM": "PORT_PIN_MODE_PWM",
    }

    dir_map = {"IN": "PORT_PIN_IN", "OUT": "PORT_PIN_OUT"}
    lvl_map = {"LOW": "PORT_PIN_LEVEL_LOW", "HIGH": "PORT_PIN_LEVEL_HIGH"}

    header = f"""\
/**
 * @file Port_Cfg.h
 * @brief Port Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef PORT_CFG_H
#define PORT_CFG_H

#include "Std_Types.h"
#include "Port.h"

#define PORT_VENDOR_ID          0x01u
#define PORT_MAX_PORTS          40u
#define PORT_MAX_PINS_PER_PORT  16u

#define PORT_PIN_ID(port, pin) ((Port_PinType)(((port) << 4u) | ((pin) & 0x0Fu)))

extern const Port_ConfigType Port_Config;

#endif /* PORT_CFG_H */
"""

    entries = []
    for pin in pins:
        mode = mode_map.get(pin["mode"].upper(), "PORT_PIN_MODE_GPIO")
        direction = dir_map.get(pin["direction"].upper(), "PORT_PIN_IN")
        level = lvl_map.get(pin["level"].upper(), "PORT_PIN_LEVEL_LOW")
        pullup = "TRUE" if pin["pullup"] else "FALSE"
        pulldown = "TRUE" if pin["pulldown"] else "FALSE"
        entries.append(
            f"    {{ PORT_PIN_ID({pin['port']}u, {pin['pin']}u), {mode}, {direction}, {level}, {pullup}, {pulldown} }},"
        )

    cfile = f"""\
#include "Port_Cfg.h"

static const Port_PinConfigType Port_PinConfigs[] = {{
{os.linesep.join(entries)}
}};

const Port_ConfigType Port_Config = {{
    Port_PinConfigs,
    (uint8)(sizeof(Port_PinConfigs) / sizeof(Port_PinConfigs[0]))
}};
"""

    write_file(os.path.join(outdir, "Port", "Port_Cfg.h"), header)
    write_file(os.path.join(outdir, "Port", "Port_Cfg.c"), cfile)


def generate_adc(module, outdir):
    groups = []
    if module is not None:
        for group in module.findall("GROUP"):
            channels = [parse_int(ch.get("ID", "0")) for ch in group.findall("CHANNEL")]
            notification = group.get("NOTIFICATION")
            groups.append({
                "id": parse_int(group.get("ID", "0")),
                "channels": channels,
                "notification": notification.strip() if notification else None,
            })

    if not groups:
        groups.append({"id": 0, "channels": [0], "notification": None})

    header = f"""\
/**
 * @file Adc_Cfg.h
 * @brief ADC Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef ADC_CFG_H
#define ADC_CFG_H

#include "Adc.h"

#define ADC_MAX_GROUPS          {len(groups)}u
"""

    group_defs = []
    for idx, group in enumerate(groups):
        group_defs.append(f"#define ADC_GROUP{idx}_ID           {group['id']}u")
        group_defs.append(f"#define ADC_GROUP{idx}_NUM_CHANNELS {len(group['channels'])}u")

    header += f"""{os.linesep.join(group_defs)}
#ifndef ADC_HW_ENABLE
#define ADC_HW_ENABLE           1u
#endif

extern const Adc_ConfigType Adc_Config;
"""

    result_decls = []
    for idx, group in enumerate(groups):
        result_decls.append(f"extern Adc_ValueGroupType Adc_Group{idx}_Results[ADC_GROUP{idx}_NUM_CHANNELS];")

    header += f"""{os.linesep.join(result_decls)}

#endif /* ADC_CFG_H */
"""

    channel_arrays = []
    group_entries = []
    result_defs = []
    notifications = set()

    for idx, group in enumerate(groups):
        channel_entries = [f"    {{ {ch}u }}," for ch in group["channels"]]
        channel_arrays.append(
            f"static const Adc_ChannelConfigType Adc_Group{idx}_Channels[ADC_GROUP{idx}_NUM_CHANNELS] = {{\n"
            f"{os.linesep.join(channel_entries)}\n}};\n"
        )
        result_defs.append(
            f"Adc_ValueGroupType Adc_Group{idx}_Results[ADC_GROUP{idx}_NUM_CHANNELS];"
        )

        notification = group["notification"]
        if notification and notification.upper() not in ("NONE", "NULL", "NULL_PTR"):
            notifications.add(notification)
            notify_ref = notification
        else:
            notify_ref = "NULL_PTR"

        group_entries.append(
            f"    {{ ADC_GROUP{idx}_ID, Adc_Group{idx}_Channels, ADC_GROUP{idx}_NUM_CHANNELS, "
            f"Adc_Group{idx}_Results, {notify_ref} }},"
        )

    cfile = f"""\
#include "Adc_Cfg.h"

{os.linesep.join(f"extern void {name}(Adc_GroupType Group);" for name in sorted(notifications))}

{os.linesep.join(channel_arrays)}

{os.linesep.join(result_defs)}

static const Adc_GroupConfigType Adc_Groups[] = {{
{os.linesep.join(group_entries)}
}};

const Adc_ConfigType Adc_Config = {{
    Adc_Groups,
    (uint8)(sizeof(Adc_Groups) / sizeof(Adc_Groups[0]))
}};
"""

    write_file(os.path.join(outdir, "Adc", "Adc_Cfg.h"), header)
    write_file(os.path.join(outdir, "Adc", "Adc_Cfg.c"), cfile)


def generate_pwm(module, outdir):
    channels = []
    for ch in module.findall("CHANNEL") if module is not None else []:
        channels.append({
            "id": parse_int(ch.get("ID", "0")),
            "port": parse_int(ch.get("PORT", "0")),
            "pin": parse_int(ch.get("PIN", "0")),
            "period": parse_int(ch.get("PERIOD", "1000")),
            "duty": parse_int(ch.get("DUTY", "5000")),
        })

    channel = channels[0] if channels else {"id": 0, "port": 0, "pin": 0, "period": 1000, "duty": 5000}

    header = f"""\
/**
 * @file Pwm_Cfg.h
 * @brief PWM Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef PWM_CFG_H
#define PWM_CFG_H

#include "Pwm.h"

#define PWM_CHANNEL_LED {channel['id']}u
#ifndef PWM_HW_ENABLE
#define PWM_HW_ENABLE 1u
#endif

extern const Pwm_ConfigType Pwm_Config;

#endif /* PWM_CFG_H */
"""

    cfile = f"""\
#include "Pwm_Cfg.h"

static Pwm_ChannelConfigType Pwm_Channels[] = {{
    {{ PWM_CHANNEL_LED, {channel['port']}u, {channel['pin']}u, {channel['period']}u, {channel['duty']}u }},
}};

const Pwm_ConfigType Pwm_Config = {{
    Pwm_Channels,
    (uint8)(sizeof(Pwm_Channels) / sizeof(Pwm_Channels[0]))
}};
"""

    write_file(os.path.join(outdir, "Pwm", "Pwm_Cfg.h"), header)
    write_file(os.path.join(outdir, "Pwm", "Pwm_Cfg.c"), cfile)


def generate_dma(module, outdir):
    channel = None
    if module is not None:
        channel = module.find("CHANNEL")
    channel_id = parse_int(channel.get("ID", "0")) if channel is not None else 0
    hw_enable = parse_bool(channel.get("HW-ENABLE", "false")) if channel is not None else False
    hw_define = "1u" if hw_enable else "0u"

    header = f"""\
/**
 * @file Dma_Cfg.h
 * @brief DMA Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef DMA_CFG_H
#define DMA_CFG_H

#define DMA_CHANNEL_ADC0 {channel_id}u
#define DMA_HW_ENABLE {hw_define}

#endif /* DMA_CFG_H */
"""
    write_file(os.path.join(outdir, "Dma", "Dma_Cfg.h"), header)


def generate_os(module, outdir):
    if module is None:
        return

    cores = []
    for core in iter_children(module, "CORES", "CORE"):
        core_id = parse_int(core.get("ID", "0"))
        tasks = []
        for task in core.findall("TASK"):
            kind_text = (task.get("KIND", "BASIC") or "BASIC").upper()
            kind = "OS_TASK_EXTENDED" if kind_text == "EXTENDED" else "OS_TASK_BASIC"
            tasks.append({
                "id": parse_int(task.get("ID", "0")),
                "core": core_id,
                "priority": parse_int(task.get("PRIORITY", "1")),
                "kind": kind,
                  "autostart": parse_int(task.get("AUTOSTART", "0")),
                  "max_activations": parse_int(task.get("MAX-ACTIVATIONS", "1")),
                  "autostart_events": parse_int(task.get("AUTOSTART-EVENTS", "0")),
                  "events_mask": parse_int(task.get("EVENTS-MASK", "0")),
                  "entry": task.get("ENTRY", "NULL_PTR"),
                  "exec_budget": parse_int(task.get("EXECUTION-BUDGET", "0")),
              })
        cores.append({"id": core_id, "tasks": tasks})

    if not cores:
        tasks = []
        for task in module.findall("TASK"):
            core_id = parse_int(task.get("CORE-ID", "0"))
            kind_text = (task.get("KIND", "BASIC") or "BASIC").upper()
            kind = "OS_TASK_EXTENDED" if kind_text == "EXTENDED" else "OS_TASK_BASIC"
            tasks.append({
                "id": parse_int(task.get("ID", "0")),
                "core": core_id,
                "priority": parse_int(task.get("PRIORITY", "1")),
                "kind": kind,
                  "autostart": parse_int(task.get("AUTOSTART", "0")),
                  "max_activations": parse_int(task.get("MAX-ACTIVATIONS", "1")),
                  "autostart_events": parse_int(task.get("AUTOSTART-EVENTS", "0")),
                  "events_mask": parse_int(task.get("EVENTS-MASK", "0")),
                  "entry": task.get("ENTRY", "NULL_PTR"),
                  "exec_budget": parse_int(task.get("EXECUTION-BUDGET", "0")),
              })
        core_map = {}
        for task in tasks:
            core_map.setdefault(task["core"], []).append(task)
        cores = [{"id": core_id, "tasks": tasks} for core_id, tasks in core_map.items()]

    cores.sort(key=lambda item: item["id"])
    for core in cores:
        core["tasks"].sort(key=lambda item: item["id"])

    all_tasks = [task for core in cores for task in core["tasks"]]
    task_count = max((task["id"] for task in all_tasks), default=-1) + 1
    core_count = max((core["id"] for core in cores), default=0) + 1

    counters = []
    for counter in iter_children(module, "COUNTERS", "COUNTER"):
        counters.append({
            "id": parse_int(counter.get("ID", "0")),
            "max": parse_int(counter.get("MAXALLOWEDVALUE", "0xFFFFFFFF")),
            "ticksperbase": parse_int(counter.get("TICKSPERBASE", "1")),
            "mincycle": parse_int(counter.get("MINCYCLE", "1")),
        })
    counters.sort(key=lambda item: item["id"])
    counter_count = max((counter["id"] for counter in counters), default=-1) + 1

    alarms = []
    for alarm in iter_children(module, "ALARMS", "ALARM"):
        alarms.append({
            "id": parse_int(alarm.get("ID", "0")),
            "counter_id": parse_int(alarm.get("COUNTER-ID", "0")),
            "task_id": parse_int(alarm.get("TASK-ID", "0")),
            "event_mask": parse_int(alarm.get("EVENT-MASK", "0")),
            "activate_task": parse_int(alarm.get("ACTIVATE-TASK", "1")),
        })
    alarms.sort(key=lambda item: item["id"])
    alarm_count = max((alarm["id"] for alarm in alarms), default=-1) + 1

    resources = []
    for res in iter_children(module, "RESOURCES", "RESOURCE"):
        resources.append({
            "id": parse_int(res.get("ID", "0")),
            "ceiling": parse_int(res.get("CEILING-PRIORITY", "1")),
        })
    resources.sort(key=lambda item: item["id"])
    resource_count = max((res["id"] for res in resources), default=-1) + 1

    schedule_tables = []
    for table in iter_children(module, "SCHEDULE-TABLES", "SCHEDULE-TABLE"):
        expiry_points = []
        for ep in table.findall("EXPIRY-POINT"):
            expiry_points.append({
                "offset": parse_int(ep.get("OFFSET", "0")),
                "task_id": parse_int(ep.get("TASK-ID", "0")),
                "event_mask": parse_int(ep.get("EVENT-MASK", "0")),
                "activate_task": parse_int(ep.get("ACTIVATE-TASK", "1")),
            })
        sync_text = (table.get("SYNC-STRATEGY", "NONE") or "NONE").strip().upper()
        if sync_text in ("EXPLICIT", "OS_SCHEDTBL_SYNC_EXPLICIT"):
            sync_strategy = "OS_SCHEDTBL_SYNC_EXPLICIT"
        elif sync_text in ("IMPLICIT", "OS_SCHEDTBL_SYNC_IMPLICIT"):
            sync_strategy = "OS_SCHEDTBL_SYNC_IMPLICIT"
        else:
            sync_strategy = "OS_SCHEDTBL_SYNC_NONE"
        schedule_tables.append({
            "id": parse_int(table.get("ID", "0")),
            "counter_id": parse_int(table.get("COUNTER-ID", "0")),
            "repeating": 1 if parse_bool(table.get("REPEATING", "false")) else 0,
            "sync_strategy": sync_strategy,
            "sync_max_dev": parse_int(table.get("SYNC-MAX-DEVIATION", "0")),
            "expiry_points": expiry_points,
        })
    schedule_tables.sort(key=lambda item: item["id"])
    schedule_table_count = max((table["id"] for table in schedule_tables), default=-1) + 1

    isrs = []
    for isr in iter_children(module, "ISRS", "ISR"):
        category_text = (isr.get("CATEGORY", "2") or "2").strip().upper()
        if category_text in ("1", "CAT1", "CATEGORY1", "OS_ISR_CATEGORY_1"):
            category = "OS_ISR_CATEGORY_1"
        else:
            category = "OS_ISR_CATEGORY_2"
        isrs.append({
            "id": parse_int(isr.get("ID", "0")),
            "core": parse_int(isr.get("CORE-ID", "0")),
            "category": category,
            "entry": isr.get("ENTRY", "NULL_PTR"),
            "exec_budget": parse_int(isr.get("EXECUTION-BUDGET", "0")),
        })
    isrs.sort(key=lambda item: item["id"])
    isr_count = max((isr["id"] for isr in isrs), default=-1) + 1

    core_defs = [f"#define OS_CORE{core_id} {core_id}u" for core_id in range(core_count)]

    header = f"""\
/**
 * @file Os_Cfg.h
 * @brief AUTOSAR OS configuration (generated)
 * @details Generated from ARXML
 */

#ifndef OS_CFG_H
#define OS_CFG_H

#include "Std_Types.h"
#include "Os_Types.h"

#define OS_NUM_CORES {core_count}u

typedef uint8 Os_CoreIdType;
{os.linesep.join(core_defs)}

typedef uint8 Os_TaskKindType;
#define OS_TASK_BASIC    0u
#define OS_TASK_EXTENDED 1u

  typedef struct {{
      TaskType TaskId;
      Os_CoreIdType CoreId;
      uint8 Priority;
      Os_TaskKindType Kind;
      uint8 Autostart;
      uint8 MaxActivations;
      EventMaskType AutoStartEvents;
      EventMaskType EventsMask;
      TickType ExecutionBudget;
      void (*Entry)(void);
  }} Os_TaskConfigType;

typedef struct {{
    Os_CoreIdType CoreId;
    const Os_TaskConfigType* Tasks;
    uint8 TaskCount;
}} Os_CoreConfigType;

typedef struct {{
    CounterType CounterId;
    AlarmBaseType Base;
}} Os_CounterConfigType;

typedef struct {{
    AlarmType AlarmId;
    CounterType CounterId;
    TaskType TaskId;
    EventMaskType EventMask;
    uint8 ActivateTask;
}} Os_AlarmConfigType;

  typedef struct {{
      ResourceType ResourceId;
      uint8 CeilingPriority;
  }} Os_ResourceConfigType;

  typedef struct {{
      TickType Offset;
      TaskType TaskId;
      EventMaskType EventMask;
      uint8 ActivateTask;
  }} Os_SchedTblExpiryPointType;

  typedef struct {{
      ScheduleTableType ScheduleTableId;
      CounterType CounterId;
      uint8 Repeating;
      uint8 ExpiryPointCount;
      Os_SchedTblSyncType SyncStrategy;
      TickType SyncMaxDeviation;
      const Os_SchedTblExpiryPointType* ExpiryPoints;
  }} Os_ScheduleTableConfigType;

  typedef struct {{
      IsrType IsrId;
      Os_CoreIdType CoreId;
      Os_IsrCategoryType Category;
      TickType ExecutionBudget;
      void (*Entry)(void);
  }} Os_IsrConfigType;
  
  #define OS_TASK_COUNT {task_count}u
  #define OS_COUNTER_COUNT {counter_count}u
  #define OS_ALARM_COUNT {alarm_count}u
  #define OS_RESOURCE_COUNT {resource_count}u
  #define OS_SCHEDULE_TABLE_COUNT {schedule_table_count}u
  #define OS_ISR_COUNT {isr_count}u
  
  extern const Os_CoreConfigType Os_CoreConfigs[OS_NUM_CORES];
  extern const Os_CounterConfigType Os_CounterConfigs[OS_COUNTER_COUNT];
  extern const Os_AlarmConfigType Os_AlarmConfigs[OS_ALARM_COUNT];
  extern const Os_ResourceConfigType Os_ResourceConfigs[OS_RESOURCE_COUNT];
  extern const Os_ScheduleTableConfigType Os_ScheduleTableConfigs[OS_SCHEDULE_TABLE_COUNT];
  extern const Os_IsrConfigType Os_IsrConfigs[OS_ISR_COUNT];

#endif /* OS_CFG_H */
"""

    task_arrays = []
    core_entries = []
    for core in cores:
        core_id = core["id"]
        tasks = core["tasks"]
        if tasks:
            task_entries = []
            for task in tasks:
                  task_entries.append(
                    f"    {{ {task['id']}u, OS_CORE{core_id}, {task['priority']}u, {task['kind']}, "
                    f"{task['autostart']}u, {task['max_activations']}u, {task['autostart_events']}u, "
                    f"{task['events_mask']}u, {task['exec_budget']}u, {task['entry']} }},"
                  )
            task_arrays.append(
                f"static const Os_TaskConfigType Os_Core{core_id}_Tasks[] = {{\n"
                f"{os.linesep.join(task_entries)}\n}};\n"
            )
            core_entries.append(
                f"    {{ OS_CORE{core_id}, Os_Core{core_id}_Tasks, "
                f"(uint8)(sizeof(Os_Core{core_id}_Tasks) / sizeof(Os_Core{core_id}_Tasks[0])) }},"
            )
        else:
            core_entries.append(f"    {{ OS_CORE{core_id}, NULL_PTR, 0u }},")

    counter_entries = [
        f"    {{ {counter['id']}u, {{ {counter['max']}u, {counter['ticksperbase']}u, {counter['mincycle']}u }} }},"
        for counter in counters
    ]
    alarm_entries = [
        f"    {{ {alarm['id']}u, {alarm['counter_id']}u, {alarm['task_id']}u, {alarm['event_mask']}u, {alarm['activate_task']}u }},"
        for alarm in alarms
    ]
    resource_entries = [
        f"    {{ {res['id']}u, {res['ceiling']}u }},"
        for res in resources
    ]

    sched_tbl_arrays = []
    sched_tbl_entries = []
    for table in schedule_tables:
        ep_entries = []
        for ep in table["expiry_points"]:
            ep_entries.append(
                f"    {{ {ep['offset']}u, {ep['task_id']}u, {ep['event_mask']}u, {ep['activate_task']}u }},"
            )
        if ep_entries:
            array_name = f"Os_SchedTbl{table['id']}_ExpiryPoints"
            sched_tbl_arrays.append(
                f"static const Os_SchedTblExpiryPointType {array_name}[] = {{\n"
                f"{os.linesep.join(ep_entries)}\n}};\n"
            )
            sched_tbl_entries.append(
                f"    {{ {table['id']}u, {table['counter_id']}u, {table['repeating']}u, "
                f"(uint8)(sizeof({array_name}) / sizeof({array_name}[0])), "
                f"{table['sync_strategy']}, {table['sync_max_dev']}u, {array_name} }},"
            )
        else:
            sched_tbl_entries.append(
                f"    {{ {table['id']}u, {table['counter_id']}u, {table['repeating']}u, 0u, "
                f"{table['sync_strategy']}, {table['sync_max_dev']}u, NULL_PTR }},"
            )

    isr_entries = [
        f"    {{ {isr['id']}u, OS_CORE{isr['core']}, {isr['category']}, {isr['exec_budget']}u, {isr['entry']} }},"
        for isr in isrs
    ]

    cfile = f"""\
#include "Os_Cfg.h"
#include "Os_Tasks.h"
#include "Os_Isr.h"

{os.linesep.join(task_arrays)}
{os.linesep.join(sched_tbl_arrays)}

const Os_CoreConfigType Os_CoreConfigs[OS_NUM_CORES] = {{
{os.linesep.join(core_entries)}
}};

const Os_CounterConfigType Os_CounterConfigs[OS_COUNTER_COUNT] = {{
{os.linesep.join(counter_entries)}
}};

const Os_AlarmConfigType Os_AlarmConfigs[OS_ALARM_COUNT] = {{
{os.linesep.join(alarm_entries)}
}};

const Os_ResourceConfigType Os_ResourceConfigs[OS_RESOURCE_COUNT] = {{
{os.linesep.join(resource_entries)}
}};

const Os_ScheduleTableConfigType Os_ScheduleTableConfigs[OS_SCHEDULE_TABLE_COUNT] = {{
{os.linesep.join(sched_tbl_entries)}
}};

const Os_IsrConfigType Os_IsrConfigs[OS_ISR_COUNT] = {{
{os.linesep.join(isr_entries)}
}};
"""

    write_file(os.path.join(outdir, "Os", "Os_Cfg.h"), header)
    write_file(os.path.join(outdir, "Os", "Os_Cfg.c"), cfile)


def collect_input_paths(args, parser):
    if args.input and args.input_dir:
        parser.error("Use either --input or --input-dir, not both.")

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
        return paths

    if args.input:
        return [args.input]

    parser.error("Missing --input or --input-dir.")
    return []


def main():
    parser = argparse.ArgumentParser(description="Generate AUTOSAR config from ARXML subset.")
    parser.add_argument("--input", help="Input EcuC.arxml")
    parser.add_argument("--input-dir", help="Directory with module ARXML files")
    parser.add_argument("--output", required=True, help="Output directory (generated/)")
    args = parser.parse_args()

    paths = collect_input_paths(args, parser)
    try:
        modules = load_modules_from_paths(paths)
    except ValueError as exc:
        print(f"ERROR: {exc}")
        raise SystemExit(1)
    outdir = args.output

    generate_ecum(modules.get("EcuM"), outdir)
    generate_det(modules.get("Det"), outdir)
    generate_bswm(modules.get("BswM"), outdir)
    generate_cansm(modules.get("CanSM"), outdir)
    generate_comm(modules.get("ComM"), outdir)
    generate_com(modules.get("Com"), outdir)
    generate_pdur(modules.get("PduR"), outdir)
    generate_canif(modules.get("CanIf"), outdir)
    generate_cantrcv(modules.get("CanTrcv"), outdir)
    generate_nm(modules.get("Nm"), outdir)
    generate_cannm(modules.get("CanNm"), outdir)
    generate_cantp(modules.get("CanTp"), outdir)
    generate_wdgif(modules.get("WdgIf"), outdir)
    generate_wdgm(modules.get("WdgM"), outdir)
    generate_can(modules.get("Can"), outdir)
    generate_mcu(modules.get("Mcu"), outdir)
    generate_port(modules.get("Port"), outdir)
    generate_adc(modules.get("Adc"), outdir)
    generate_pwm(modules.get("Pwm"), outdir)
    generate_dma(modules.get("Dma"), outdir)
    generate_os(modules.get("Os"), outdir)


if __name__ == "__main__":
    main()
