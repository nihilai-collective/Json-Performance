
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1902.42 | 0.0299374 | 1304.23ms | 11579 | 4890 | 14766.2 | 5804.51 | 0.14734 | 2.70975 | 13.0168 | 2.43199 | 0.00151844 | 2.55734e-05 | 8.14181e-06 | 1(Win) | true |
| simdjson (ondemand) | 1765.26 | 0.21209 | 1345.64ms | 11579 | 80 | 14081.7 | 6255.51 | 0.014989 | 2.93282 | 13.8184 | 2.33518 | 0.00186437 | 1.51136e-05 | 0 | 2(Loss) | true |
