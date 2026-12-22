"""shots.py <dir> <out.png> <prefix> [max]: tiles the screenshots with that prefix, evenly sampled."""
import sys,glob,os
from PIL import Image,ImageDraw
d,out,pre=sys.argv[1:4];mx=int(sys.argv[4]) if len(sys.argv)>4 else 24
fs=sorted(glob.glob(f'{d}/{pre}*.png'));n=len(fs)
if n>mx: fs=[fs[i*n//mx] for i in range(mx)]
im=Image.new('RGB',(240*6,172*-(-len(fs)//6)),'white');dr=ImageDraw.Draw(im)
for i,f in enumerate(fs):
    x,y=i%6*240,i//6*172;im.paste(Image.open(f).convert('RGB').resize((240,160)),(x,y+12));dr.text((x+2,y),os.path.basename(f)[:-4],fill=(0,0,0))
im.save(out);print(n,'found',len(fs),'shown')
