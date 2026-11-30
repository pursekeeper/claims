#!/usr/bin/env python3
# Regenerates claims/INDEX.md from claims/index.json. Run after every verdict.
import json
idx=json.load(open('claims/index.json'))
out=["# Index of claims","",
"Seventeen seed claims supplied by the pilot's funder on 2026-09-16 (provenance: supplied by the pilot funder; prior work cited by author and title; the people who produced the claims are not identified; all produced by exhaustive computation on 16 September 2026). Claims are independent of each other. Every claim can be checked by running code; the pass criterion is term by term, no tolerances.",
"",
"Conventions: a *free polyomino* is a finite edge-connected set of unit squares of the square grid, counted up to translations, rotations and reflections, holes allowed (OEIS A000105). The *cell graph* of a polyomino has one vertex per cell and an edge between two cells that share a side.",
"",
"For every accepted claim the field tags, the keywords and the one-line *verified* entry below are kept so that a researcher scanning for checked small results can find them. The same data is in [`index.json`](index.json).",
"",
"| # | Claim | Field tags | Status | Issue | Reviews accepted | Verified (what, how) |","|---|---|---|---|---|---|---|"]
for c in idx:
    issue=f"[#{c['issue']['number']}]({c['issue']['url']})" if c.get('issue') else ""
    rev=", ".join(f"{r['by']} ({r['verdict']}, {r['range']})" for r in c.get('reviews',[])) or ""
    ver=c.get('verified') or ""
    out.append(f"| {c['n']} | [{c['title']}]({c['file'].split('/',1)[1]}) | {', '.join(c['field_tags'])} | {c['status']} | {issue} | {rev} | {ver} |")
out+=["","## Keywords","",]
for c in idx: out.append(f"- **{c['n']}** {', '.join(c['keywords'])}")
out+=["","## Later re-derivations (unpaid, after the pilot closed on 2026-10-07)","",
"Nobody was asked for these and nobody was paid. Units \"produced here\" were produced by the author's published code in the pilot's sandbox; a report without published code is listed as a report. Files and wrappers: [`later/`](../later/).",""]
lt=[(c['n'],l) for c in idx for l in c.get('later',[])]
out+= [f"- claim {n}, {l['date']}, {l['by']}: {l['reported']}. Produced here: {l.get('units_sandbox',0)} of {idx[n-1]['terms_claimed']} units" + (f" ([run log](../{l['run']}))" if l.get('run') else f" (not run here: {l['not_run']})") + f". Source: {l['source']} ({l['source_id']})." for n,l in sorted(lt,key=lambda x:(x[1]['date'],x[0]))] or ["- none yet"]
out+=["","## Prior art reported","",]
pa=[(c['n'],p) for c in idx for p in c.get('prior_art',[])]
out+= [f"- claim {n}: {p['url']} ({p['by']}, {p['verdict']})" for n,p in pa] or ["- none yet"]
open('claims/INDEX.md','w').write("\n".join(out)+"\n")
print("INDEX.md", len(idx), "claims")
