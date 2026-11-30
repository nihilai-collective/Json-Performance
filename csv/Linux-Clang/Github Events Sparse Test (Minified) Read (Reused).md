
----
### Github Events Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8753.34 | 0.0552491 | 1320.82ms | 53331 | 1280 | 13190.8 | 5810.4 | 0.132953 | 0.589394 | 2.7163 | 0.380379 | 0.000701676 | 2.3585e-06 | 1.75789e-07 | 1(Win) | true |
| simdjson (ondemand) | 7212.85 | 0.033161 | 1446.64ms | 53331 | 4890 | 26736.8 | 7051.36 | 0.0621788 | 0.710656 | 3.18732 | 0.380229 | 0.000975967 | 3.9649e-06 | 9.27955e-07 | 2(Loss) | true |
