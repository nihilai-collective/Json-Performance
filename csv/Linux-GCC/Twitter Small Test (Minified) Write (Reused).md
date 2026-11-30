
----
### Twitter Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 9921.18 | 0.299694 | 744.465ms | 2963 | 160 | 116.577 | 284.819 | 0.350128 | 0.59233 | 1.38778 | 0.202497 | 0.000337496 | 2.10935e-05 | 0 | 1(Win) | true |
| simdjson (reflection) | 8133.96 | 0.103991 | 747.421ms | 2963 | 40 | 5.22051 | 347.4 | 0.298335 | 0.705636 | 1.68579 | 0.244347 | 0.000337496 | 1.68748e-05 | 0 | 2(Loss) | true |
| Glaze | 5986.89 | 0.683255 | 763.278ms | 2963 | 160 | 1663.97 | 471.988 | 0.250964 | 0.933726 | 2.53156 | 0.36517 | 0.000337496 | 1.89841e-05 | 2.10935e-06 | 3(Loss) | true |
