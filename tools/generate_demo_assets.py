"""Generate original demo geometry, textures, cubemaps and non-musical sound effects.
All coordinates are normalized, then scaled to the original scene dimensions.
No external assets are needed. Python 3 standard library only.
"""
import math, random, struct, wave, zlib
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]/'res'
R=random.Random(4427)
def png(p,w,h,fn):
 p.parent.mkdir(parents=True,exist_ok=True)
 def chunk(t,d):return struct.pack('>I',len(d))+t+d+struct.pack('>I',zlib.crc32(t+d)&0xffffffff)
 rows=[]
 for y in range(h):
  row=bytearray([0])
  for x in range(w):row.extend(int(max(0,min(255,c))) for c in fn(x,y))
  rows.append(row)
 p.write_bytes(b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',w,h,8,2,0,0,0))+chunk(b'IDAT',zlib.compress(b''.join(rows),9))+chunk(b'IEND',b''))
COLORS={'wood':(139,91,49),'darkwood':(73,45,29),'red':(156,51,43),'roof':(54,63,75),'cream':(230,216,185),'glass':(65,118,146),'dark':(29,35,43),'white':(240,239,222),'gold':(226,162,50),'yellow':(241,193,58),'orange':(241,113,36),'green':(72,113,57),'gray':(121,132,142),'asphalt':(48,52,58),'line':(235,195,70),'brick':(135,89,73),'blue':(50,108,170),'painting':(192,119,95),'bulb':(255,230,173),'metal':(80,92,102),'face':(244,228,195)}
def colour_tex(p,key):
 base=COLORS[key]
 def f(x,y):
  d=1.5*math.sin(x*.29)+2.5*math.sin(y*.7)+R.uniform(-3,3)
  if key in ['wood','darkwood']:d+=8*math.sin(y*0.4+math.sin(x*.08))
  if key=='brick':d-=19 if y%12<1 or (x+(6 if y//12%2 else 0))%18<1 else 0
  if key=='painting':return (125+80*math.sin(x*.09+y*.04),100+74*math.cos(x*.055-y*.11),118+60*math.sin(y*.07))
  return tuple(c+d for c in base)
 png(p,64,64,f)
class Mesh:
 def __init__(self,name,lo,hi):self.name=name;self.lo=lo;self.hi=hi;self.lines=['# Original YOEngine public demo asset','mtllib model.mtl'];self.n=0;self.mats=set()
 def face(self,points,mat):
  self.mats.add(mat); self.lines.append('usemtl '+mat)
  p=[tuple(self.lo[i]+v[i]*(self.hi[i]-self.lo[i]) for i in range(3)) for v in points];a,b,c=p[:3];u=[b[i]-a[i] for i in range(3)];v=[c[i]-a[i] for i in range(3)];normal=(u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]);l=math.sqrt(sum(q*q for q in normal));normal=tuple(q/l for q in normal) if l>1e-10 else (0,1,0)
  for i,q in enumerate(p):
   self.lines += ['v %.6f %.6f %.6f'%q,'vt %f %f'%([(0,0),(1,0),(1,1),(0,1)][i%4]),'vn %.6f %.6f %.6f'%normal]
  ids=list(range(self.n+1,self.n+1+len(p)));self.n+=len(p)
  for i in range(1,len(ids)-1):self.lines.append('f '+' '.join(f'{k}/{k}/{k}' for k in (ids[0],ids[i],ids[i+1])))
 def box(self,a,b,m):
  x,y,z=a;X,Y,Z=b;v=[(x,y,z),(X,y,z),(X,Y,z),(x,Y,z),(x,y,Z),(X,y,Z),(X,Y,Z),(x,Y,Z)]
  for f in [(0,3,2,1),(4,5,6,7),(0,4,7,3),(1,2,6,5),(0,1,5,4),(3,7,6,2)]:self.face([v[i] for i in f],m)
 def ellipsoid(self,c,r,m,steps=12,rings=6):
  def pt(i,j):
   t=math.pi*j/rings;f=2*math.pi*i/steps;return (c[0]+r[0]*math.sin(t)*math.cos(f),c[1]+r[1]*math.cos(t),c[2]+r[2]*math.sin(t)*math.sin(f))
  for j in range(rings):
   for i in range(steps):
    p=[pt(i,j),pt(i+1,j),pt(i+1,j+1),pt(i,j+1)]
    if j==0:self.face([p[0],p[2],p[3]],m)
    elif j==rings-1:self.face([p[0],p[1],p[2]],m)
    else:self.face(p,m)
 def roof(self,x0,x1,y0,y1,z0,z1,m):
  a=(x0,y0,z0);b=(x1,y0,z0);c=((x0+x1)/2,y1,z0);d=(x0,y0,z1);e=(x1,y0,z1);f=((x0+x1)/2,y1,z1)
  for pts in [(a,c,b),(d,e,f),(a,d,f,c),(b,c,f,e),(a,b,e,d)]:self.face(pts,m)
 def finish(self):
  p=ROOT/'models'/self.name;p.mkdir(parents=True,exist_ok=True);(p/'model.obj').write_text('\n'.join(self.lines)+'\n',encoding='ascii')
  text=''
  for m in sorted(self.mats):text+=f'newmtl {m}\nKa 0.1 0.1 0.1\nKd 1 1 1\nKs 0.15 0.15 0.15\nNs 16\nmap_Kd {m}.png\n\n';colour_tex(p/(m+'.png'),m)
  (p/'model.mtl').write_text(text,encoding='ascii');print(self.name, self.n, 'vertices',flush=True)
def model(n,lo,hi):return Mesh(n,lo,hi)
m=model('barn',(-468,0,-730),(586,1007,1049));m.box((.05,0,.06),(.95,.65,.94),'red');m.roof(.015,.985,.65,.97,.015,.985,'roof')
for z in [(.048,.06),(.94,.952)]:
 m.box((.35,.03,z[0]),(.65,.5,z[1]),'darkwood');m.box((.48,.03,z[0]-.005),(.52,.5,z[1]+.005),'cream')
 for x in [.12,.76]:m.box((x,.36,z[0]),(x+.12,.51,z[1]),'glass')
for x in [.055,.905]:
 for z0,z1 in [(.043,.058),(.942,.957)]:m.box((x,0,z0),(x+.04,.65,z1),'cream')
m.finish()
m=model('chicken',(-26.29,0,-32.4),(26.29,140.5,34.8));m.ellipsoid((.5,.4,.46),(.37,.29,.36),'cream');m.ellipsoid((.5,.72,.68),(.24,.2,.24),'yellow');m.ellipsoid((.5,.72,.91),(.11,.055,.09),'orange');m.ellipsoid((.32,.77,.78),(.037,.045,.04),'dark');m.ellipsoid((.68,.77,.78),(.037,.045,.04),'dark');m.ellipsoid((.5,.94,.67),(.1,.055,.07),'red');m.ellipsoid((.16,.43,.45),(.12,.18,.23),'white');m.ellipsoid((.84,.43,.45),(.12,.18,.23),'white');m.ellipsoid((.5,.46,.12),(.15,.16,.12),'darkwood')
for x in [.37,.63]:m.box((x-.04,.04,.45),(x+.04,.2,.52),'orange');m.box((x-.075,0,.42),(x+.075,.055,.62),'orange')
m.finish()
m=model('car',(-1.088,0,-1.79),(1.088,1.716,1.667));m.box((.08,.18,.04),(.92,.56,.96),'blue');m.box((.19,.56,.27),(.81,.88,.72),'glass');m.box((.16,.87,.25),(.84,.97,.74),'blue');m.box((.05,.23,.015),(.95,.32,.07),'gray');m.box((.05,.23,.93),(.95,.32,.985),'gray')
for x in [.13,.87]:
 for z in [.24,.76]:m.ellipsoid((x,.18,z),(.13,.18,.14),'dark');m.ellipsoid((x,.18,z),(.132,.1,.085),'gray')
 m.box((x-.06,.39,.02),(x+.06,.49,.05),'red');m.box((x-.06,.39,.95),(x+.06,.49,.98),'white')
m.finish()
m=model('fence',(-.695,-.054,-21.249),(34.004,4.823,.385))
for i in range(11):
 x=i/10;m.box((x-.012,0,.93),(x+.012,.96,.985),'darkwood')
for i in range(7):
 z=i/6;m.box((.01,0,z-.02),(.045,.96,z+.02),'darkwood')
for y in [.28,.67]:m.box((0,y,.945),(1,y+.09,.98),'wood');m.box((.018,y,0),(.04,y+.09,.97),'wood')
m.finish()
m=model('landscape',(-1,-0.008,-2.107),(1,0,2.093));m.face([(0,1,0),(0,1,1),(1,1,1),(1,1,0)],'green');m.finish()
m=model('grass',(-25.115,-.01,-25.175),(25.115,0,25.175));m.face([(0,1,0),(0,1,1),(1,1,1),(1,1,0)],'green');m.finish()
m=model('painting',(.003,.776,-.738),(.024,1.73,.734));m.box((.1,0,0),(.8,1,1),'darkwood');m.box((.8,.07,.07),(1,.93,.93),'painting');m.finish()
city_rng=random.Random(7241)
m=model('city',(-14,0,-12.5),(13,25,12.5));m.box((0,0,0),(1,.008,1),'asphalt')
for xx in range(5):
 for zz in range(5):
  if xx==2 or zz==2:continue
  x=.04+xx*.19;z=.04+zz*.19;h=city_rng.uniform(.11,.82);m.box((x,.008,z),(x+.13,h,z+.13),['brick','gray','cream','blue'][city_rng.randrange(4)]);m.box((x-.005,h,z-.005),(x+.135,h+.009,z+.135),'roof')
  for y in [i*.045 for i in range(1,int(h/.045))]:
   for w in [.025,.078]:m.box((x+w,y,z-.002),(x+w+.027,y+.02,z+.001),'glass');m.box((x+w,y,z+.129),(x+w+.027,y+.02,z+.132),'glass')
m.box((.54,.008,.18),(.60,.81,.27),'brick');m.box((.535,.81,.175),(.605,.825,.275),'roof')
# Hollow chimney: the opening surrounds the scene-two portal at (8,100,-35).
for a,b in [((.54,.825,.18),(.562,.92,.27)),((.59,.825,.18),(.60,.92,.27)),((.562,.825,.18),(.59,.92,.205)),((.562,.825,.244),(.59,.92,.27))]:m.box(a,b,'brick')
for a,b in [((.538,.92,.178),(.562,.927,.272)),((.59,.92,.178),(.602,.927,.272)),((.562,.92,.178),(.59,.927,.205)),((.562,.92,.244),(.59,.927,.272))]:m.box(a,b,'cream')
for y in [i*.055 for i in range(1,14)]:
 for x in [.55,.578]:m.box((x,y,.178),(x+.012,y+.025,.179),'glass')
m.finish()
m=model('clock_tower',(-1.317,0,-1.484),(.692,3.841,-1.125));m.box((.21,0,.2),(.79,.76,.95),'brick');m.box((.1,.55,.12),(.9,.91,.98),'cream');m.roof(.03,.97,.91,1,.04,1,'roof');m.ellipsoid((.5,.74,.1),(.34,.14,.08),'face',24,8)
for i in range(12):
 a=i*math.pi/6;x=.5+math.sin(a)*.26;y=.74+math.cos(a)*.107;m.box((x-.009,y-.006,.015),(x+.009,y+.006,.03),'dark')
m.box((.49,.74,.01),(.51,.83,.03),'dark');m.box((.5,.73,.01),(.65,.75,.03),'dark');m.finish()
m=model('street',(-2.447,-.0013,-.2305),(-.522,.0215,.518));m.box((0,0,0),(1,.6,1),'asphalt');m.box((0,.6,.015),(1,1,.055),'gray');m.box((0,.6,.945),(1,1,.985),'gray')
for x in [0,.25,.5,.75]:m.box((x,.6,.49),(x+.12,.7,.51),'line')
m.finish()
m=model('streetlight',(-.103,0,-1.097),(.103,6.707,1.097));m.box((.1,0,.48),(.9,.86,.52),'metal');m.box((.1,.85,.05),(.9,.88,.95),'metal')
for z in [.07,.93]:m.box((0,.82,z-.065),(1,.91,z+.065),'roof');m.box((.1,.79,z-.045),(.9,.82,z+.045),'bulb')
m.finish()
m=model('lamp',(-.0294,-.075,-.0294),(.0294,.0294,.0294));m.ellipsoid((.5,.68,.5),(.48,.28,.48),'bulb');m.box((.27,.0,.27),(.73,.48,.73),'metal');m.finish()
# Seamless cubemaps based on normalized direction, with continuous gradients.
faces={'right':lambda u,v:(1,-v,-u),'left':lambda u,v:(-1,-v,u),'top':lambda u,v:(u,1,v),'bottom':lambda u,v:(u,-1,-v),'front':lambda u,v:(u,-v,1),'back':lambda u,v:(-u,-v,-1)}
for mode in ['green','night']:
 for name,orient in faces.items():
  def pixel(x,y):
   vx,vy,vz=orient(2*x/255-1,2*y/255-1);length=math.sqrt(vx*vx+vy*vy+vz*vz);vx/=length;vy/=length;vz/=length
   if vy<0:
    t=min(1.,-vy*2);base=(68,88,48) if mode=='green' else (18,26,34);return tuple(c*(1-.35*t) for c in base)
   if mode=='green':
    t=vy**.65;h=(194,214,222);z=(56,128,193);cloud=max(0,math.sin(vx*11+vz*8+vy*6)*math.sin(vz*7-vy*13)-.68)*60;return tuple(h[i]*(1-t)+z[i]*t+cloud for i in range(3))
   t=vy**.45;h=(57,67,92);z=(7,14,39);star=70 if (math.sin(vx*197.9+vz*235.7)*math.sin(vy*211.3-vx*91.2)>.997 and vy>.15) else 0;return tuple(h[i]*(1-t)+z[i]*t+star for i in range(3))
  png(ROOT/'skyboxes'/mode/(name+'.png'),256,256,pixel)
# Original non-musical ambient and spatial SFX; 16-bit mono PCM.
rate=22050;sr=ROOT/'sound';sr.mkdir(parents=True,exist_ok=True)
def wav(name,length,fn):
 n=int(rate*length);data=bytearray();last=0
 for i in range(n):
  t=i/rate;noise=R.uniform(-1,1);last=.95*last+.05*noise;s=max(-1,min(1,fn(t,noise,last)));data.extend(struct.pack('<h',int(s*32767)))
 with wave.open(str(sr/(name+'.wav')),'wb') as w:w.setparams((1,2,rate,n,'NONE','not compressed'));w.writeframes(data)
wav('forest',12,lambda t,n,l:(.15*l+.02*n)*(.7+.3*math.sin(t*1.6)))
wav('car',4,lambda t,n,l:(.12*math.sin(2*math.pi*(68*t+4*t*t))+.09*math.sin(2*math.pi*(137*t+7*t*t))+.08*l)*min(1,t*8,(4-t)*8))
if not (sr/'chicken.wav').exists():wav('chicken',2,lambda t,n,l:.13*math.sin(2*math.pi*(330*t+90*math.sin(20*t)))*max(0,math.sin(t*14))**9*(1-t/2)+.025*n*max(0,math.sin(t*14))**6)
wav('chime_effect',2,lambda t,n,l:.23*math.exp(-t*3)*math.sin(2*math.pi*613*t)+.06*math.exp(-t*6)*math.sin(2*math.pi*1092*t))
wav('clock-ticking',4,lambda t,n,l:(.14*n+.08*math.sin(2*math.pi*950*t))*math.exp(-((t%.5)*100)))
print('Generated all original scene assets and sound effects.',flush=True)
