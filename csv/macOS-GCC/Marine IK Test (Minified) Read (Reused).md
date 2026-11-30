
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 638.619 | 0.432009 | 9909.56ms | 1834197 | 160 | 2.24034e+10 | 2.73908e+06 | 0.646869 | 1(Win) | true |
| Jsonifier | 630.389 | 0.43346 | 9803.66ms | 1834197 | 160 | 2.3147e+10 | 2.77484e+06 | 0.43294 | 2(Loss) | true |
| Jsonifier (two-stage) | 541.755 | 0.934373 | 5149.1ms | 1834197 | 30 | 2.73054e+10 | 3.22882e+06 | 1.56736 | 3(Loss) | true |
| Glaze | 528.262 | 0.613279 | 5457.99ms | 1834197 | 80 | 3.29913e+10 | 3.31128e+06 | 1.30263 | 4(Loss) | true |
| simdjson (ondemand) | 500.692 | 0.898647 | 5845.52ms | 1834197 | 40 | 3.94266e+10 | 3.49362e+06 | 0.562366 | 5(Loss) | true |
