
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2610.68 | 0.0638256 | 865.706ms | 3808 | 1280 | 1008.99 | 1391.05 | 0.0390738 | 2.02708 | 7.45772 | 1.24002 | 0.000775506 | 3.81598e-05 | 1.0258e-06 | 1(Win) | true |
| simdjson (ondemand) | 2576.21 | 0.0517614 | 858.935ms | 3808 | 4890 | 2603.46 | 1409.66 | 0.134248 | 2.04538 | 7.47085 | 1.21429 | 0.0003046 | 5.67098e-05 | 1.39089e-05 | 2(Loss) | true |
