# P2 Preparation Notes — Prince

## Your role
You handled **waitlist fairness**, **swap undo**, and **conflict detection**.

## What you did in `main.cpp`
- `WaitEntry` and `WaitCompare` for waitlist priority.
- `waitlist` as a priority queue.
- `fairnessQueue` as a rotating queue to avoid repeated rejection.
- `addCompatibility()` and `isCompatible()` for conflict checks.
- `isCompatibleWithRoom()` for validating swaps against room occupants.
- `SwapRecord` and `swapStack` for undo support.
- `undoLastSwap()` to restore previous allocations.
- Fresh waitlist snapshots now get reinserted whenever fairness changes, so students do not get lost due to stale queue entries.
- `undoLastSwap()` now validates room state before restoring, so it does not claim success when the room map no longer matches the saved swap.

## How to present it
Explain that your module makes the system **fair and safe**:
- Priority queue helps choose who should be reconsidered first.
- Rotation prevents the same students from being ignored repeatedly.
- Compatibility checks prevent invalid roommate/swap situations.
- Undo stack gives rollback support after swaps.
- Stale snapshot handling is important because the queue stores state snapshots, not live references.

## Viva points to prepare
1. Why use a priority queue for waitlist?
2. Why do you need both waitlist and fairness queue?
3. How does undo work in your system?
4. What happens if two students are incompatible?
5. Why is conflict detection important before swaps?

## Short answers
- **Priority queue**: helps process most urgent waitlisted students first.
- **Fairness queue**: ensures rotation and avoids repeated rejection.
- **Undo stack**: stores before/after allocation states for rollback.
- **Conflict detection**: stops incompatible pairings/swaps.
- **Stale snapshot fix**: every change to wait time/fairness now pushes a fresh waitlist entry.

## Good demo line
“My part protects fairness and correctness: the waitlist is prioritized, repeated rejection is reduced, and swaps can be rolled back safely.”
