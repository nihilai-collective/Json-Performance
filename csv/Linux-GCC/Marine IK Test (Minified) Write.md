
----
### Marine IK Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1654.73 | 0.0860593 | 7066.32ms | 1922245 | 160 | 1.45438e+08 | 1.10785e+06 | 0.716104 | 1.49615 | 1(Win) | true |
| simdjson (reflection) | 1010.1 | 0.162093 | 5614.08ms | 1922245 | 160 | 1.38465e+09 | 1.81487e+06 | 0.0757342 | 2.45087 | 2(Loss) | true |
| Glaze | 865.224 | 0.134976 | 6409.29ms | 1833577 | 80 | 5.95308e+08 | 2.02102e+06 | 0.0565238 | 2.86132 | 3(Loss) | true |
