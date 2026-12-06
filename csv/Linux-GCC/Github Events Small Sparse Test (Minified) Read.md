
----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5063.84 | 0.110766 | 744.739ms | 1691 | 4890 | 608.487 | 318.466 | 0.0504337 | 1.14636 | 4.2602 | 0.648137 | 0.00103725 | 4.17221e-05 | 4.95828e-06 | 1(Win) | true |
| simdjson (ondemand) | 3895.19 | 0.113357 | 754.819ms | 1691 | 4890 | 1077.05 | 414.014 | 0.0969586 | 1.44132 | 5.11177 | 0.726789 | 0.000861048 | 4.5713e-05 | 2.17681e-06 | 2(Loss) | true |
