
----
### Marine IK Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1657.18 | 0.101089 | 7026.96ms | 1922245 | 30 | 3.75149e+07 | 1.10621e+06 | 0.0419896 | 1.49392 | 1(Win) | true |
| simdjson (reflection) | 1018.76 | 0.0847852 | 5627.27ms | 1922245 | 160 | 3.72424e+08 | 1.79945e+06 | 0.586381 | 2.43014 | 2(Loss) | true |
| Glaze | 875.173 | 0.417 | 6128.52ms | 1833577 | 160 | 1.11072e+10 | 1.99805e+06 | 1.77968 | 2.82884 | 3(Loss) | true |
