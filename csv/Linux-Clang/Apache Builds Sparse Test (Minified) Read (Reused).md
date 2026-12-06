
----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3123.92 | 0.0171684 | 4117.99ms | 94653 | 4890 | 120348 | 28895.8 | 0.0706713 | 1.62611 | 7.63582 | 1.31107 | 0.0041358 | 6.45345e-06 | 3.37688e-06 | 1(Win) | true |
| simdjson (ondemand) | 2268.56 | 0.0173034 | 5203.91ms | 94653 | 4890 | 231813 | 39790.9 | 0.0696234 | 2.22301 | 9.14223 | 1.51294 | 0.00703264 | 8.40439e-06 | 4.64078e-06 | 2(Loss) | true |
