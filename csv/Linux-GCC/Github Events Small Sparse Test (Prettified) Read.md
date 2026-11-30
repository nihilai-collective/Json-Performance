
----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5563.79 | 0.129231 | 751.498ms | 2158 | 320 | 73.121 | 369.897 | 0.0261966 | 1.02562 | 3.79935 | 0.550046 | 0.000915199 | 2.17215e-05 | 1.4481e-06 | 1(Win) | true |
| simdjson (ondemand) | 4905.06 | 0.064858 | 754.507ms | 2158 | 1280 | 94.7875 | 419.573 | 0.0825553 | 1.13868 | 4.26506 | 0.576923 | 0.000463754 | 4.16329e-05 | 6.15443e-06 | 2(Loss) | true |
