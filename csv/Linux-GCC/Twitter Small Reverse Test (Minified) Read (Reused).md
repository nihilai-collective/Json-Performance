
----
### Twitter Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 903.931 | 0.0340915 | 1025.79ms | 2821 | 4890 | 5034.27 | 2976.24 | 0.0719148 | 5.74398 | 24.5158 | 4.42609 | 0.00223347 | 6.79247e-05 | 2.38498e-05 | 1(Win) | true |
| simdjson (ondemand) | 400.19 | 0.0321382 | 1398.85ms | 2821 | 2560 | 11949.7 | 6722.6 | 0.119428 | 12.9285 | 58.4498 | 11.7579 | 0.0100499 | 6.20347e-05 | 1.21854e-05 | 2(Loss) | true |
