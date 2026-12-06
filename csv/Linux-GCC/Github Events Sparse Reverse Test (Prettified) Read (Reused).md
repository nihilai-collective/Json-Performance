
----
### Github Events Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6930.71 | 0.0406469 | 1641.04ms | 65103 | 1280 | 16971.2 | 8958.25 | 0.0585872 | 0.746165 | 3.69192 | 0.557701 | 0.00138838 | 2.54405e-06 | 1.56003e-07 | 1(Win) | true |
| simdjson (ondemand) | 4987.15 | 0.0675807 | 1992.18ms | 65103 | 320 | 22651.3 | 12449.4 | 0.0605585 | 1.03529 | 4.9467 | 0.768936 | 0.00189042 | 3.07206e-06 | 3.36006e-07 | 2(Loss) | true |
