
----
### Instruments Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15001.3 | 0.0576353 | 749.316ms | 4669 | 2560 | 74.9215 | 296.821 | 0.0961625 | 0.384593 | 1.22746 | 0.154637 | 0.000214262 | 2.52664e-05 | 1.43065e-05 | 1(Win) | true |
| simdjson (reflection) | 11901.4 | 0.241708 | 757.504ms | 4669 | 30 | 24.5333 | 374.133 | 0.0445276 | 0.477911 | 1.51381 | 0.16299 | 0.000214179 | 2.85571e-05 | 2.85571e-05 | 2(Loss) | true |
| Glaze | 4709.59 | 0.247055 | 816.467ms | 4669 | 4890 | 26679.4 | 945.454 | 0.545755 | 1.1309 | 2.95716 | 0.386378 | 0.000215449 | 2.63672e-05 | 8.62846e-06 | 3(Loss) | true |
