"""List matching move IDs/names, or look up the class of a move."""
import json,sys
from pathlib import Path
d=json.loads((Path(__file__).parent/'catalog.json').read_text())
q=' '.join(sys.argv[1:]).lower().strip()
if not q:
 for k in sorted({x for m in d['moves'] for x in m['tags']}):print(k)
else:
 tags={q}
 for mod in d['modifiers']:
  if q in (mod['name'].lower(),mod['id'].lower()):tags=set(mod['match_any'])
 for m in d['moves']:
  if q==m['name'].lower() or tags.intersection(m['tags']):
   boosts=[x['name'] for x in d['modifiers'] if set(x['match_any']).intersection(m['tags'])]
   print(f"{m['name']}: {m['type']} / {m['category']} | {', '.join(m['tags'])} | matches: {', '.join(boosts) or 'none'}")
