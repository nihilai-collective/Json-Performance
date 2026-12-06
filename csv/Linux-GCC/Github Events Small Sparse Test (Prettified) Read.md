
----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5440.02 | 0.146044 | 752.612ms | 2158 | 320 | 97.6826 | 378.312 | 0.0957285 | 1.04964 | 3.91057 | 0.5519 | 0.000923888 | 3.04101e-05 | 1.4481e-06 | 1(Win) | true |
| simdjson (ondemand) | 4804.55 | 0.239799 | 755.241ms | 2158 | 80 | 84.4076 | 428.35 | 0.0932945 | 1.18519 | 4.26923 | 0.57924 | 0.000886237 | 1.15848e-05 | 0 | 2(Loss) | true |
