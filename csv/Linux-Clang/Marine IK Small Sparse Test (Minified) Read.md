
----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4061.75 | 0.129564 | 824.118ms | 4604 | 2560 | 5021.7 | 1080.99 | 0.0955602 | 1.31046 | 6.51347 | 1.01434 | 0.000702344 | 1.89204e-05 | 4.24224e-06 | 1(Win) | true |
| simdjson (ondemand) | 3898.73 | 0.0731197 | 823.889ms | 4604 | 1280 | 867.969 | 1126.19 | 0.0761113 | 1.36568 | 6.91507 | 0.961121 | 0.000593913 | 1.56114e-05 | 5.59975e-06 | 2(Loss) | true |
