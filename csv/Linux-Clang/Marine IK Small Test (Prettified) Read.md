
----
### Marine IK Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2757.7 | 0.10148 | 685.01ms | 18245 | 30 | 1229.91 | 6309.53 | 0.353762 | 0.893646 | 1(Win) | true |
| Jsonifier | 2428.59 | 0.187529 | 720.524ms | 18245 | 2560 | 462122 | 7164.56 | 0.167526 | 1.01536 | 2(Loss) | true |
| simdjson (ondemand) | 1839.42 | 0.320798 | 959.522ms | 18245 | 640 | 589345 | 9459.39 | 0.186585 | 1.34206 | 3(Loss) | true |
| Glaze | 1727.97 | 0.112286 | 1015.59ms | 18245 | 40 | 5113.54 | 10069.5 | 0.0210989 | 1.42882 | 4(Loss) | true |
