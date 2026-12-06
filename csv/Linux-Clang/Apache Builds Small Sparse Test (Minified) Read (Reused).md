
----
### Apache Builds Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3842.91 | 0.0898248 | 778.55ms | 2632 | 4890 | 1683.27 | 653.169 | 0.0266375 | 1.42704 | 5.8579 | 0.93693 | 0.000762365 | 4.38212e-05 | 9.63445e-06 | 1(Win) | true |
| simdjson (ondemand) | 2917.68 | 0.0479323 | 799.453ms | 2632 | 2560 | 435.306 | 860.297 | 0.0129423 | 1.84715 | 7.20707 | 1.10562 | 0.000770861 | 3.33931e-05 | 2.81986e-06 | 2(Loss) | true |
