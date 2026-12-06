
----
### Marine IK Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2856.12 | 0.179875 | 873.843ms | 4604 | 1280 | 9787.43 | 1537.3 | 0.407294 | 1.83783 | 9.25326 | 1.7298 | 0.000959594 | 4.37799e-05 | 2.12112e-05 | 1(Win) | true |
| simdjson (ondemand) | 2198.71 | 0.118812 | 914.732ms | 4604 | 640 | 3602.75 | 1996.95 | 0.0566949 | 2.38562 | 13.3732 | 2.37446 | 0.00115049 | 1.73083e-05 | 3.39379e-07 | 2(Loss) | true |
