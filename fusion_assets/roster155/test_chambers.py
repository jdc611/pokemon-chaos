"""Verify map registration, original chamber data, shrine gates and reachable exits."""
import json,struct
from collections import deque
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def read(p):return (ROOT/p).read_text()
def test_chambers():
    rows=json.loads(read('fusion_assets/roster155/chambers.json'))
    groups=json.loads(read('data/maps/map_groups.json'))
    layouts=json.loads(read('data/layouts/layouts.json'))['layouts']
    assert len(rows)==4
    assert groups['gMapGroup_Dungeons_Frlg'][-4:]==[r['map'] for r in rows]
    assert [l['id'] for l in layouts[-4:]]==[r['layout'] for r in rows]
    script_linker=read("data/event_scripts.s")
    for r in rows:
        assert script_linker.count(f'.include "data/maps/{r["map"]}/scripts.inc"')==1
        l=next(l for l in layouts if l['id']==r['layout'])
        w,h=r['width'],r['height'];assert (l['width'],l['height'])==(w,h)
        b=(ROOT/l['blockdata_filepath']).read_bytes();assert len(b)==w*h*2
        tiles=struct.unpack('<%dH'%(w*h),b)
        floor=r['passable'];assert floor&0xc00==0 and floor>>12==3
        assert all(t in (floor,r['wall']) for t in tiles)
        assert len((ROOT/l['border_filepath']).read_bytes())==8
        m=json.loads(read('data/maps/'+r['map']+'/map.json'))
        assert m['id']==r['id'] and m['layout']==r['layout']
        assert not m['allow_escaping'] and len(m['object_events'])==3
        assert tuple(r['shrine'])==(m['object_events'][0]['x'],m['object_events'][0]['y'])
        assert m['object_events'][0]['flag'].startswith('FLAG_HIDE_')
        assert m['object_events'][1]['flag']=='0'
        start=tuple(r['spawn']);blocked={tuple(r[x]) for x in ('exit','shrine','lore')}
        seen={start};queue=deque([start])
        while queue:
            x,y=queue.popleft()
            for a,b in [(x+1,y),(x-1,y),(x,y+1),(x,y-1)]:
                if 0<=a<w and 0<=b<h and tiles[b*w+a]==floor and (a,b) not in seen|blocked:
                    seen.add((a,b));queue.append((a,b))
        for x,y in blocked:
            assert any((x+a,y+b) in seen for a,b in [(0,1),(0,-1),(1,0),(-1,0)])
        host=read('data/maps/'+r['host']+'/scripts.inc')
        assert 'goto_if_unset FLAG_SYS_GAME_CLEAR, FusionEntrance_' in host
        assert 'goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, FusionEntrance_' in host
        assert f"setwildbattle SPECIES_{r['guardian']}, {r['level']}" in host
        assert 'special FusionOriginCaptured' in host
        assert f"warp {r['id']}, {r['spawn'][0]}, {r['spawn'][1]}" in host
        local=read('data/maps/'+r['map']+'/scripts.inc')
        assert 'goto_if_set FLAG_FOUGHT_' in local and 'setflag FLAG_HIDE_' in local
        host_map=json.loads(read('data/maps/'+r['host']+'/map.json'))
        assert f"warp {host_map['id']}, {r['return_xy'][0]}, {r['return_xy'][1]}" in local
    print('Four original legendary chambers: layout registry, gates, capture state and navigable exits passed.')
if __name__=='__main__':test_chambers()
