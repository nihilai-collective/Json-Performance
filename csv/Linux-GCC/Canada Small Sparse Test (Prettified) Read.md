
----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 12936.7 | 0.0518115 | 798.464ms | 11579 | 4890 | 956.434 | 853.585 | 0.0567224 | 0.417008 | 2.09474 | 0.223681 | 0.000173345 | 1.06144e-05 | 2.41958e-06 | 1(Win) | true |
| simdjson (ondemand) | 10993.4 | 0.0575807 | 813.933ms | 11579 | 4890 | 1635.83 | 1004.47 | 0.0532123 | 0.486457 | 2.45177 | 0.232576 | 0.000188251 | 8.75995e-06 | 6.53464e-07 | 2(Loss) | true |
