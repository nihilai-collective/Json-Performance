
----
### Discord Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4029.1 | 0.130634 | 830.256ms | 4857 | 1280 | 2886.99 | 1149.64 | 0.113019 | 1.31007 | 5.50793 | 0.869879 | 0.000710476 | 3.68347e-05 | 6.75571e-06 | 1(Win) | true |
| simdjson (ondemand) | 3716.95 | 0.106639 | 839.821ms | 4857 | 1280 | 2260.5 | 1246.18 | 0.121455 | 1.43269 | 6.02018 | 0.830142 | 0.000278432 | 4.35904e-05 | 1.78544e-05 | 2(Loss) | true |
