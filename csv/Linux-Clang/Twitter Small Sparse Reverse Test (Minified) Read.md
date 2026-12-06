
----
### Twitter Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4328.36 | 0.101032 | 782.838ms | 2889 | 80 | 33.0872 | 636.538 | 0.265811 | 1.26801 | 5.13049 | 0.833506 | 0.000722568 | 2.59605e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3636.57 | 0.0686832 | 799.082ms | 2889 | 4890 | 1324.1 | 757.627 | 0.0628571 | 1.47482 | 5.97439 | 0.86016 | 0.00086882 | 4.62229e-05 | 1.01931e-05 | 2(Loss) | true |
