# P3 Preparation Notes — Sneha

## Your role
You handled **allocation scoring**, **no-show prediction using DP**, and **sorting logic**.

## What you did in `main.cpp`
- `computeScoreAndNoShow()` for weighted allocation scoring.
- `predictNoShow()` for DP-based no-show probability estimation.
- `tryAllocateStudent()` for greedy room allocation.
- Sorting inside `allocateCycle()` using:
  - allocation score
  - room preference
  - seniority
- Special-needs priority logic before allocation.

## How to present it
Explain that your module decides **who gets allocated first**:
- Higher CGPA and seniority increase allocation score.
- Special-needs students are prioritized.
- No-show probability helps avoid wasting rooms.
- Sorting makes allocation deterministic and explainable.

## Viva points to prepare
1. What is the formula for allocation score?
2. Why use greedy allocation here?
3. How does the DP-based no-show prediction work?
4. Why are distance, family background, and previous pattern used?
5. How does tie-breaking in sorting work?

## Short answers
- **Allocation score**: CGPA multiplied by seniority, plus special-needs bonus.
- **DP**: combines multiple probability sources into one final no-show estimate.
- **Greedy**: chooses the best available candidate first.
- **Tie-breakers**: room preference first, then seniority.

## Good demo line
“My part ranks students using a weighted score and predicts no-show risk, so the hostel assigns rooms more efficiently.”

