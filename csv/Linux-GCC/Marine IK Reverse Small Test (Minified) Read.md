
----
### Marine IK Reverse Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 764.8 | 0.116249 | 583.232ms | 4604 | 30 | 1336.21 | 5741 | 0.104039 | 3.22138 | 1(Win) | true |
| Jsonifier (two-stage) | 718.706 | 0.135464 | 622.805ms | 4604 | 30 | 2054.65 | 6109.2 | 0.010368 | 3.42845 | 2(Loss) | true |
| simdjson (reflection) | 649.513 | 0.15261 | 696.816ms | 4604 | 2560 | 272460 | 6760.01 | 0.0536298 | 3.79629 | 3(Loss) | true |
| Glaze | 626.927 | 0.0892554 | 724.073ms | 4604 | 40 | 1563.02 | 7003.55 | 0.0915363 | 3.93303 | 4(Loss) | true |
| simdjson (ondemand) | 490.892 | 0.215227 | 904.188ms | 4604 | 1280 | 474353 | 8944.36 | 0.344011 | 5.0275 | 5(Loss) | true |
