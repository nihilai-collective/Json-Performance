
----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4581.58 | 0.0430887 | 820.338ms | 4857 | 4890 | 927.986 | 1011 | 0.0896009 | 1.1612 | 4.93515 | 0.739758 | 0.0010619 | 2.29467e-05 | 2.18941e-06 | 1(Win) | true |
| simdjson (ondemand) | 4252.73 | 0.082462 | 828.848ms | 4857 | 2560 | 2065.13 | 1089.18 | 0.0127334 | 1.25275 | 5.44966 | 0.701256 | 0.000248112 | 3.67543e-05 | 1.51199e-05 | 2(Loss) | true |
