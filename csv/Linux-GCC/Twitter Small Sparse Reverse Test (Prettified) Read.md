
----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5310.17 | 0.0706832 | 782.111ms | 3808 | 4890 | 1142.66 | 683.893 | 0.338886 | 1.02499 | 4.32327 | 0.65021 | 0.000844901 | 2.62605e-05 | 4.72582e-06 | 1(Win) | true |
| simdjson (ondemand) | 4767.86 | 0.0771954 | 789.214ms | 3808 | 320 | 110.632 | 761.681 | 0.12817 | 1.13871 | 4.88472 | 0.679622 | 0.000619584 | 2.54399e-05 | 8.20641e-07 | 2(Loss) | true |
