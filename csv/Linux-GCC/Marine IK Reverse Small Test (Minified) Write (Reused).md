
----
### Marine IK Reverse Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2091.82 | 0.0641474 | 228.526ms | 4918 | 40 | 82.7462 | 2242.15 | 0.0215613 | 1.16913 | 1(Win) | true |
| simdjson (reflection) | 1487.54 | 0.0336493 | 317.213ms | 4918 | 80 | 90.05 | 3152.97 | 0.0309327 | 1.6503 | 2(Loss) | true |
| Glaze | 1139.94 | 0.0439898 | 402.757ms | 4604 | 160 | 459.338 | 3851.71 | 0.241383 | 2.15681 | 3(Loss) | true |
