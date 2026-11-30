
----
### Canada Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 5466.1 | 0.0876075 | 9545.72ms | 2090234 | 640 | 6.53277e+07 | 364685 | 0.15513 | 0.933084 | 5.09756 | 0.738336 | 0.00258836 | 0.0712597 | 0.000110158 | 1(Win) | true |
| Jsonifier (generic) | 5322.34 | 0.180096 | 9781.16ms | 2090234 | 80 | 3.63984e+07 | 374535 | 0.00485245 | 0.95611 | 4.7195 | 0.756396 | 0.00577176 | 0.0746321 | 0.000129926 | 2(Loss) | true |
