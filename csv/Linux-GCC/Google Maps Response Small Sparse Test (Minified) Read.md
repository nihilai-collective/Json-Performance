
----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2521.43 | 0.0725856 | 879.87ms | 4390 | 2560 | 3718.57 | 1660.42 | 0.0680136 | 2.08072 | 9.56469 | 1.68109 | 0.00116867 | 2.56264e-05 | 3.91515e-06 | 1(Win) | true |
| simdjson (ondemand) | 1929.86 | 0.0695035 | 929.885ms | 4390 | 1280 | 2910.06 | 2169.4 | 0.00460979 | 2.7057 | 11.3606 | 1.91298 | 0.00309154 | 4.64479e-05 | 1.51267e-05 | 2(Loss) | true |
