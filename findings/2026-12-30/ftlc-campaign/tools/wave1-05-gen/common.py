import csv, os, re
WT="/home/nick/workspace/01a2c69f-8bd5-7748-ae93-b9f15ae0e0e2"
TASKS=WT+"/findings/2026-12-30/ftlc-campaign/tasks"
PAGES={}
for r in csv.DictReader(open(WT+"/findings/2026-12-30/ftlc-campaign/matrix/untested-100-batches.tsv"),delimiter="\t"):
    PAGES[r["batch_id"]]=r["pages"].split(",")
HEADER = "// FLAGS: -pthread\n"
def sn(s):
    return re.sub(r'[^a-z0-9]+','-',s.lower()).strip('-')
def emit(batch, codes, header_for=None):
    pages = PAGES[batch]
    assert len(codes)==len(pages), (batch, len(codes), len(pages))
    for i,(p,c) in enumerate(zip(pages,codes),1):
        slug = "%02d-%s" % (i, sn(p))
        d = "%s/%s/%s" % (TASKS,batch,slug)
        os.makedirs(d, exist_ok=True)
        hdr = header_for[i] if header_for and i in header_for else ""
        open(d+"/case.cpp","w").write(hdr+c)
        open(d+"/page.txt","w").write(p)
    print(batch, len(pages), "written")
