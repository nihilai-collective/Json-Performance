
----
### Apache Builds Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3220.13 | 0.0171374 | 4025.25ms | 94653 | 4890 | 112855 | 28032.4 | 0.0778666 | 1.57324 | 7.45995 | 1.30962 | 0.00350559 | 1.4093e-05 | 1.03921e-05 | 1(Win) | true |
| simdjson (ondemand) | 2310.43 | 0.0238304 | 5135.78ms | 94653 | 2560 | 221915 | 39069.8 | 0.0589618 | 2.19211 | 9.09829 | 1.5022 | 0.00645677 | 1.93676e-05 | 1.49766e-05 | 2(Loss) | true |
