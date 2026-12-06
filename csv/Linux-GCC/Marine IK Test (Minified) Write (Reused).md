
----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1595.48 | 0.0426404 | 7392.29ms | 1922245 | 40 | 9.60146e+06 | 1.14899e+06 | 0.140476 | 1.55169 | 1(Win) | true |
| simdjson (reflection) | 1090.79 | 0.0303453 | 5252.37ms | 1922245 | 80 | 2.0807e+07 | 1.68062e+06 | 0.080971 | 2.26969 | 2(Loss) | true |
| Glaze | 960.994 | 0.0525105 | 5824.74ms | 1833577 | 160 | 1.46073e+08 | 1.81961e+06 | 1.88292 | 2.57622 | 3(Loss) | true |
