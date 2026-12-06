
----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3100.54 | 0.0854879 | 867.506ms | 4857 | 160 | 260.97 | 1493.93 | 0.12944 | 1.67878 | 7.25015 | 1.26024 | 0.000630533 | 1.54416e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2201.92 | 0.1437 | 921.946ms | 4857 | 640 | 5848.26 | 2103.62 | 0.0432105 | 2.34544 | 10.2355 | 1.70723 | 0.00211808 | 1.31897e-05 | 1.2868e-06 | 2(Loss) | true |
