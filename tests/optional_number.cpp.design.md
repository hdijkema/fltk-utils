# Optional numeric component contracts

One owned native window/control exercises the actual embedded input and repeat
callbacks, not a duplicated parser. It checks blank versus explicit zero, silent
setters, comma/plus/whitespace, notification counts, clamping, invalid edits retained
through arrows, step preserving edits, display precision preserving exact values,
explicit retyped zero and native child resize. It creates no normal preferences,
documents or clipboard state and does not automate physical input. The same source
is compiled against installed headers/exports by tests/consumer.
