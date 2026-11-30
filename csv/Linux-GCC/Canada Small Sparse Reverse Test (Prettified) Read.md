
----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10329.5 | 0.0469396 | 819.505ms | 11579 | 4890 | 1231.32 | 1069.03 | 0.137867 | 0.517209 | 2.703 | 0.358753 | 0.00026105 | 1.56302e-05 | 4.9628e-06 | 1(Win) | true |
| simdjson (ondemand) | 9177.42 | 0.0405234 | 832.129ms | 11579 | 4890 | 1162.58 | 1203.24 | 0.00501177 | 0.577453 | 3.04102 | 0.363589 | 0.000262746 | 1.10029e-05 | 8.30076e-07 | 2(Loss) | true |
