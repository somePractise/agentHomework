# System Architecture (EXAMPLE)

## Overview
- Logical components: Event Detector, Event Store, Log Output

## Interfaces
- Detector → Store: `Event{timestamp, code}`
- Store → Log Output: `GetLastN(n)`

## Allocations
- SW implements Event Store and Log Output.

## Review
- See Architecture_Review_Record.md
