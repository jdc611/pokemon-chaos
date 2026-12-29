# Fusion machine rules

Approved production design; not yet an implemented mechanism.

## Eligibility

- Standard recipes consume exactly two specified parent species.
- Only explicitly registered special recipes may consume three parents. The primordial ocean/earth/atmosphere dragon is the first planned triple recipe; exact name and species pending confirmation.
- Every parent must be at least level 40, fully evolved (or naturally single-stage), and credited with 15 individual battle victories involving active participation and a successful move.
- Passive experience, rare candies, and battles in which that individual did not actively participate do not count toward the battle requirement.
- Track participation per individual, not per species. Both wild and trainer victories qualify.
- Output inherits the lowest level among all parents.

## Machine behavior

- Show two slots by default. Offer a third slot only for an explicitly supported three-parent recipe; reject unsupported combinations.
- Validate the exact required species, eligibility, and distinct individual identities regardless of selection order; preview the result and explicitly confirm permanent consumption.
- Commit the transaction atomically: remove all required parents and create exactly one fusion. Invalid selection, cancellation, or failed creation must leave the party unchanged.
- No unrestricted three-parent mixing and no partial consumption.
- Development-only sprite testing may use separate debug shortcuts; do not expose those shortcuts in production.
