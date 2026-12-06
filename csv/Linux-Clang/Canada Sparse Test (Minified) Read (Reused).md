
----
### Canada Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8424.49 | 0.0233642 | 6716.19ms | 2251027 | 1280 | 4.53719e+06 | 254822 | 0.0485446 | 0.599571 | 3.10721 | 0.407765 | 0.00211789 | 0.0497104 | 1.52118e-06 | 1(Win) | true |
| simdjson (ondemand) | 7531.02 | 0.0447263 | 7448.98ms | 2251027 | 40 | 650189 | 285054 | 0.0676031 | 0.670971 | 3.49931 | 0.393434 | 0.00195135 | 0.0485731 | 1.77697e-07 | 2(Loss) | true |
