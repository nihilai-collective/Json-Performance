
----
### Canada Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 5435.79 | 0.0676511 | 9557.69ms | 2090234 | 1280 | 7.87815e+07 | 366718 | 0.0670216 | 0.937062 | 5.09748 | 0.738318 | 0.00257372 | 0.0712033 | 0.000123443 | 1(Win) | true |
| Jsonifier (generic) | 5350.96 | 0.101645 | 9796.45ms | 2090234 | 320 | 4.58822e+07 | 372532 | 0.148588 | 0.954254 | 4.71941 | 0.756378 | 0.00573681 | 0.0745457 | 8.76606e-05 | 2(Loss) | true |
