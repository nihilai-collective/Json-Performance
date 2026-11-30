
----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7090.22 | 0.0268177 | 4292ms | 264040 | 4890 | 443579 | 35514.8 | 0.0428887 | 0.712054 | 3.43237 | 0.484169 | 0.00128875 | 2.58141e-06 | 1.00608e-06 | 1(Win) | true |
| simdjson (ondemand) | 6118 | 0.0376994 | 4853.51ms | 264040 | 2560 | 616352 | 41158.6 | 0.00162099 | 0.825518 | 3.88719 | 0.435811 | 0.00101549 | 6.6766e-06 | 4.12017e-06 | 2(Loss) | true |
