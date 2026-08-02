# NobroRTOS integration

NiusDisplay is a `nobro-display` ecosystem member. NobroRTOS owns bounded
queueing, regions, deadlines, cancellation, lifecycle, recovery, and
render-buffer ownership. NiusDisplay owns the panel/controller/module database
and translates accepted work into bus operations.

The Arduino integration is supplied by `NobroNiusDisplay.h` in the NobroRTOS
Arduino package. It uses caller-owned storage and does not allocate. Controller
and module inventories remain data in NiusDisplay; NobroRTOS does not create a
source adapter for every display model.

Maturity is composition-specific:

- a successful target build may establish `compiled`;
- adapter lifecycle and result tests may establish `implemented`;
- simulation and valid frame receipts remain simulation evidence;
- only an exact wired panel run may establish `physical`.

Image packaging belongs to NiusBurner. Physical programming, debug, recovery,
and restoration are delegated to a separate programmer/debugger tool.
