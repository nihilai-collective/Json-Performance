
----
### Discord Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2902 | 0.0312635 | 2881.67ms | 56369 | 2560 | 85861.7 | 18524.3 | 0.0177227 | 1.74482 | 8.32811 | 1.41211 | 0.00253682 | 1.41714e-05 | 8.35039e-06 | 1(Win) | true |
| simdjson (ondemand) | 2659.28 | 0.0265645 | 3054.93ms | 56369 | 4890 | 141015 | 20215.1 | 0.0156657 | 1.89865 | 8.83321 | 1.35626 | 0.00297931 | 1.63109e-05 | 8.87738e-06 | 2(Loss) | true |
