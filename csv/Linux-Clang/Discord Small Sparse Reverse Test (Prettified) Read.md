
----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3833.24 | 0.145817 | 888.797ms | 6701 | 1280 | 7564.37 | 1667.14 | 0.21216 | 1.36225 | 5.8151 | 0.984331 | 0.000445829 | 2.52994e-05 | 1.06094e-05 | 1(Win) | true |
| simdjson (ondemand) | 2928.75 | 0.108694 | 931.302ms | 6701 | 1280 | 7200 | 2182.01 | 0.0882275 | 1.78031 | 8.02716 | 1.19878 | 0.00156157 | 3.40434e-05 | 1.17753e-05 | 2(Loss) | true |
