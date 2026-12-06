
----
### Discord Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4900.19 | 0.0523449 | 815.356ms | 4857 | 4890 | 1197.2 | 945.269 | 0.0151874 | 1.08953 | 4.83817 | 0.699609 | 0.000821912 | 3.1578e-05 | 9.76812e-06 | 1(Win) | true |
| simdjson (ondemand) | 4051.87 | 0.0675568 | 834.376ms | 4857 | 320 | 190.86 | 1143.17 | 0.510498 | 1.31616 | 5.39366 | 0.707844 | 0.00135758 | 2.05888e-05 | 0 | 2(Loss) | true |
