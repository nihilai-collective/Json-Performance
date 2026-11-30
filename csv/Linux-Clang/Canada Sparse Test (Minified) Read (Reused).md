
----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 7060.22 | 0.0735828 | 7411.26ms | 2090234 | 640 | 2.7624e+07 | 282343 | 0.133085 | 0.722582 | 3.65776 | 0.418387 | 0.00257963 | 0.0493961 | 0.000107977 | 1(Win) | true |
| Jsonifier (generic) | 6921.9 | 0.131161 | 7504.47ms | 2090234 | 320 | 4.56559e+07 | 287985 | 0.0125251 | 0.734188 | 3.27964 | 0.436428 | 0.0057157 | 0.0503586 | 0.000212369 | 2(Loss) | true |
