# Design Partner Email — Radar Wedge (AURIX TC377 / SRR)

**Send by:** 2026-04-30
**Target:** Tier-1 suppliers or radar ECU startups building SRR/MRR with AURIX TC3xx
**Sender:** Daniel Turcu, Thinking in Code

---

## Subject line options

A) Mini AUTOSAR for SRR ECUs on AURIX — 30 min on your scoping?
B) Open-source AUTOSAR Classic for TC377 radar ECUs — design partner seat available

Recommendation: A for cold outreach to engineering contacts; B for business development contacts.

---

## Email body

Subject: Mini AUTOSAR for SRR ECUs on AURIX — 30 min on your scoping?

Hi [Name],

I'm building an open-core AUTOSAR Classic R24-11 stack targeting the Infineon TC377
(HITEX TriBoard as reference hardware) for SRR/radar ECUs — dual-qualified path to
ISO 26262 ASIL B and IEC 61508 SIL 2.

The short pitch: the Vector/ETAS/EB stacks work, but they charge separately for
every module, hide the implementation behind tool-qualification opacity, and make
open-source community builds impossible. MiniAUTOSAR ships under Apache 2.0. The
qualified edition adds the safety dossier on top; the community edition is the same
code.

**Honest current state (because you'll ask):**
The host build passes 24 unit tests (Com, PduR, CanIf, CanSM, CanNm, CanTp, WdgM).
The TC377 CAN MCAL is being rebuilt from scratch — the previous one targeted TC27x
MultiCAN registers, which is wrong silicon. Target hardware bring-up is planned for
June 2026: CAN FD at 2Mbps on the TriBoard, then SecOC on top of that. This is not
vaporware — the architecture decision is made, the iLLD integration path is documented,
and the timeline is backed by a 10-step hardware verification checklist.

**What I'm looking for in a design partner:**
- 2–3 hours of your time over 6–8 weeks to review the API shape before it freezes
- Feedback on where the current SWS coverage gaps hurt your integration
- If it fits: a letter of intent to evaluate v0.1 against your radar ECU use case

In exchange: your name in the reference list, early access to the qualified edition
before general release, and a co-authorship offer on the integration guide if you
want it.

No commitment required. I want a 30-minute call to understand your scoping and see if
the fit is real.

Would next week work?

Daniel Turcu
Thinking in Code
[LinkedIn / phone]

---

## Personalization notes

- If target is working on AURIX TC3xx SRR/MRR: mention TC377 TriBoard directly, CAN FD
  2Mbps data-phase, SecOC authenticated radar PDUs over CAN FD as the demo scenario.
- If target is working on LRR/ADAS with higher compute: acknowledge S32G2 gateway wedge
  as the second wedge; radar ECU communicates upstream via SecOC-authenticated CAN FD.
- If target has an existing AUTOSAR stack (MICROSAR/RTA-CAR/ORIENTAIS): position as
  cost reduction for future programs or new programs where they control toolchain selection.
- If target is a startup: lead with open-source and cost angle, not qualification.

---

## Follow-up sequence

Day 0: Send email
Day 5: LinkedIn message (same pitch, shorter — 2 sentences + link to GitHub)
Day 10: If no response, send one final short follow-up: "Still relevant?" 3 lines max.
After Day 10: Move to waitlist, circle back when v0.1 hardware demo is complete.
