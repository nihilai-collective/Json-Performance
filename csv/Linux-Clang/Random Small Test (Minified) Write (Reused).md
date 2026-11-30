
----
### Random Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14073.4 | 0.169239 | 763.426ms | 5094 | 4890 | 1668.92 | 345.193 | 0.163572 | 0.401943 | 1.67314 | 0.243227 | 0.000461427 | 3.89407e-05 | 1.15618e-05 | 1(Win) | true |
| Glaze | 3898.26 | 0.505126 | 859.466ms | 5094 | 640 | 25360.4 | 1246.2 | 0.152356 | 1.33504 | 5.4413 | 0.804083 | 0.000257656 | 5.61322e-05 | 1.53367e-05 | 2(Loss) | true |
