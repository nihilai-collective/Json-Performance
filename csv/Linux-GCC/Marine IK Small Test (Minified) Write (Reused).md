
----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2503.47 | 0.0763377 | 191.597ms | 4918 | 30 | 61.3609 | 1873.47 | 0.0533485 | 0.973797 | 1(Win) | true |
| simdjson (reflection) | 1450.61 | 0.0543786 | 333.821ms | 4918 | 30 | 92.7368 | 3233.23 | 0.261515 | 1.69243 | 2(Loss) | true |
| Glaze | 1057.36 | 0.0488522 | 420.212ms | 4604 | 80 | 329.215 | 4152.51 | 0.247752 | 2.32526 | 3(Loss) | true |
