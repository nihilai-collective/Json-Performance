
----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3989.17 | 0.0616842 | 880.294ms | 6701 | 2560 | 2499.79 | 1601.98 | 0.282699 | 1.32304 | 5.71736 | 0.955977 | 0.00057833 | 3.40434e-05 | 1.55061e-05 | 1(Win) | true |
| simdjson (ondemand) | 2975.04 | 0.0396612 | 934.68ms | 6701 | 2560 | 1858.08 | 2148.06 | 0.0127824 | 1.76024 | 7.76556 | 1.23608 | 0.00188609 | 2.05776e-05 | 2.39004e-06 | 2(Loss) | true |
