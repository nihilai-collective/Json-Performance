
----
### Github Events Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5076.84 | 0.0741872 | 744.875ms | 1691 | 4890 | 271.56 | 317.651 | 0.304369 | 1.13749 | 4.13779 | 0.645772 | 0.000859476 | 7.93325e-05 | 2.5517e-05 | 1(Win) | true |
| simdjson (ondemand) | 4140.64 | 0.0542045 | 751.754ms | 1691 | 1280 | 57.0469 | 389.472 | 0.0609429 | 1.37375 | 5.09698 | 0.720284 | 0.00059229 | 2.77203e-05 | 4.15804e-06 | 2(Loss) | true |
