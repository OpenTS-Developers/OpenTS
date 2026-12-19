---
key: Hospital
summary: Heals one injured infantryman at a time at no cost.
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "no"
---

Send injured infantry to your hospital or an ally's. If the hospital is busy, they [wait beside it](/systems/repair/#hospitals-and-armories) and enter one at a time.

Set [`Ammo`](/keys/ammo/) to limit the number of patients each hospital can treat. Each admission uses one visit. Omit `Ammo` or set it to a negative value for unlimited visits.

The patient regains [`IRepairStep`](/keys/irepairstep/) strength every [`IRepairRate`](/keys/irepairrate/) interval and leaves at maximum strength. If the patient has already healed when the first interval ends, the visit still counts.

Set a [rally point](/systems/production/#rally-points) to direct patients after treatment.
