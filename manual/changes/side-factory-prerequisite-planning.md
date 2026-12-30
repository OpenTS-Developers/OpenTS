---
title: Fix the AI never planning buildings that need GDIFACTORY or NODFACTORY
category: fix
release: 0.2.0
targets:
- type: key
  id: PrerequisiteGDIFactory
  effect: changed
- type: key
  id: PrerequisiteNodFactory
  effect: changed
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero]
---

When the AI made its own [base plan](/systems/ai-base-building/#base-plan), it left out every building with `GDIFACTORY` or `NODFACTORY` in its [`Prerequisite`](/keys/prerequisite/). Now it can plan them after any building from the matching list, [`PrerequisiteGDIFactory`](/keys/prerequisitegdifactory/) or [`PrerequisiteNodFactory`](/keys/prerequisitenodfactory/).
