
----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6005.35 | 0.0232119 | 1756.11ms | 65103 | 4890 | 28161.6 | 10338.6 | 0.0867667 | 0.855889 | 3.83131 | 0.608544 | 0.00146516 | 3.28565e-06 | 9.2036e-07 | 1(Win) | true |
| simdjson (ondemand) | 4725.84 | 0.0523098 | 2041.49ms | 65103 | 160 | 7556.68 | 13137.8 | 0.0508335 | 1.09358 | 5.07083 | 0.786231 | 0.00201863 | 2.40004e-06 | 4.80009e-07 | 2(Loss) | true |
