
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2320.21 | 0.0462446 | 8079.53ms | 5373214 | 160 | 1.66899e+08 | 2.20855e+06 | 0.074584 | 2.1778 | 11.1221 | 1.94505 | 0.00509482 | 0.0506808 | 0.00110552 | 1(Win) | true |
| simdjson (ondemand) | 2138.18 | 0.0628071 | 8665.9ms | 5373214 | 160 | 3.62507e+08 | 2.39657e+06 | 0.0493918 | 2.3642 | 11.7281 | 1.80464 | 0.00495853 | 0.0500914 | 0.000306545 | 2(Loss) | true |
