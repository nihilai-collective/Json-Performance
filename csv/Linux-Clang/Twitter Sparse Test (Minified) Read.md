
----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8347.31 | 0.0280657 | 6064.89ms | 466906 | 4890 | 1.09604e+06 | 53343.7 | 0.0818882 | 0.604263 | 2.98588 | 0.415274 | 0.000785457 | 2.04102e-06 | 1.03015e-06 | 1(Win) | true |
| simdjson (ondemand) | 6832.75 | 0.127574 | 7245.09ms | 466906 | 2560 | 1.76943e+07 | 65167.9 | 0.0309645 | 0.737914 | 3.5052 | 0.376832 | 0.000923047 | 9.82448e-06 | 2.94743e-06 | 2(Loss) | true |
