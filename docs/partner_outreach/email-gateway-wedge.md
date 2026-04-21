# Design Partner Email — Gateway Wedge (NXP S32G2 / Domain Controller)

**Send by:** 2026-04-30
**Target:** Tier-1 suppliers or OEM teams building domain controllers or CAN/Ethernet
gateways with NXP S32G2 (or similar: S32G3, TC3xx with Ethernet)
**Sender:** Daniel Turcu, Thinking in Code

---

## Subject line options

A) Open-source AUTOSAR gateway stack for S32G2 — design partner seat?
B) CAN-to-Ethernet AUTOSAR gateway on S32G2 — 30 min on your scoping?

Recommendation: A for engineering contacts; B for program managers.

---

## Email body

Subject: Open-source AUTOSAR gateway stack for S32G2 — design partner seat?

Hi [Name],

I'm building MiniAUTOSAR — an open-core AUTOSAR Classic R24-11 stack with a dual-wedge
architecture: radar ECU on Infineon AURIX TC377 (wedge 1) and domain controller/gateway
on NXP S32G2 (wedge 2). Dual-qualification path: ISO 26262 ASIL B + IEC 61508 SIL 2.

The gateway wedge is what I expect interests you. The target use case: inbound CAN FD
from radar sensors (SecOC-authenticated, AUTOSAR PDU format), routed and transformed via
PduR/SomeIpXf, outbound over SOME/IP on the Ethernet backbone. The full communication
path — sensor to domain controller to cloud/vehicle network — stays within a single
qualified BSW stack.

**Honest state:**
Wedge 2 (S32G2) is in design — the AUTOSAR BSW skeleton (PduR, CanIf, EthIf/SoAd stubs)
is written; the Ethernet stack and SOME/IP transformer are pending. Wedge 1 (TC377) is
in hardware bring-up, targeted June 2026. I am talking to potential design partners now
to make sure the API shape for the gateway wedge matches actual integration needs before
it freezes.

This is not vaporware and I am not asking for money. I want 2–3 hours of your team's
time over 6–8 weeks to review the routing table design, CanIf/PduR interface, and
SomeIpXf configuration model before I lock them down for v0.1.

**What a design partner gets:**
- Early visibility into the API before it freezes
- Your use case shapes the gateway routing model
- Name in the reference list
- First access to the qualified edition before general release

30-minute call to see if the fit is real. Would next week work?

Daniel Turcu
Thinking in Code
[LinkedIn / phone]

---

## Personalization notes

- If target has S32G2 programs: mention S32G2 directly, LLCE (Low Latency
  Communication Engine) as the CAN FD peripheral, and AUTOSAR Ethernet stack
  (TcpIp/SoAd/SomeIpXf) as the outbound path.
- If target uses Vector AUTOSAR for gateway: position as a cost-reduction for next
  program, or as an open-source alternative to evaluate before vendor lock-in.
- If target is doing ADAS zonal architecture: mention SecOC-authenticated CAN FD as
  the sensor-to-zone-controller path, SOME/IP as the zone-to-backbone path.
- If target is working on a service-oriented architecture (SOA) transition: SoAd and
  SomeIpXf are the relevant modules; acknowledge these are in design and ask what
  their current gap with existing tools is.
- If target is a startup without an existing AUTOSAR stack: lead with Apache 2.0 and
  no per-seat module licensing.

---

## Follow-up sequence

Day 0: Send email
Day 5: LinkedIn message (same pitch, shorter)
Day 10: Final short follow-up. After Day 10: move to waitlist.
