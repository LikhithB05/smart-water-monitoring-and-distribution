import ast
from pathlib import Path
import random

source = Path(__file__).resolve().parents[1] / "simulation" / "recovered.py.txt"
module = ast.parse(source.read_text(encoding="utf-8"))
# Use the historical code unchanged. Skip the entry-point print and infinite loop.
module.body = [node for node in module.body if not isinstance(node, (ast.Expr, ast.While))]
state = {}
exec(compile(module, str(source), "exec"), state)
random.seed(17)
assert state['read_flow'](1) == 25.0
assert 8.0 <= state['read_flow'](0) <= 12.0
score = state['anomaly_engine']
assert not score(10, 0, 6, 28, 60)[0]
alert, value, reasons, _, label = score(25, 1, 4, 28, 60)
assert alert and value == 100 and 'sudden spike' in reasons and 'Off-time' in label
for _ in range(5):
    result = score(14, 2, 19, 28, 60)
assert result[-1] == "Leak"
assert state['decide_action'](2, 100).startswith('Reduce 10%')
state['update_baseline'](20, 0)
assert state['baselines'][0][0] == 11.5
print('PASS historical Python model: seeded flow, stable sample, spike, sustained-flow label, allocation cap and baseline update')

