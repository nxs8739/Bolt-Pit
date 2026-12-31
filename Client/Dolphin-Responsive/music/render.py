"""Optional asset rebuild: Python 3.11, numpy, scipy, FluidSynth + TimGM6mb."""
import audioop, subprocess, tempfile, sys
from pathlib import Path
import numpy as np
from scipy.io import wavfile
from scipy.signal import resample_poly
root=Path(__file__).resolve().parent
for name in ('Metadata','Paranoia'):
    with tempfile.TemporaryDirectory() as temp:
        wav=Path(temp)/'render.wav'
        subprocess.run(['fluidsynth','-ni','-q','-g','.14','-r','32000','-F',wav,sys.argv[1],root/(name+'.mid')],check=True)
        rate,stereo=wavfile.read(wav)
    assert rate==32000
    x=resample_poly(stereo.mean(axis=1),1,2)
    peak=np.max(np.abs(x))
    end=np.flatnonzero(abs(x)>peak*.002)[-1]+1600
    x=x[:end//2*2]*27000/peak
    x[:160]*=np.linspace(0,1,160)
    x[-3200:]*=np.linspace(1,0,3200)
    data,_=audioop.lin2adpcm(x.astype('int16').tobytes(),2,None)
    (root/(name+'.ima')).write_bytes(data)
