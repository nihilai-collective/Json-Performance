
----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3045.38 | 0.0731568 | 865.837ms | 4857 | 2560 | 3169.58 | 1520.99 | 0.060647 | 1.73417 | 7.31522 | 1.28886 | 0.00118225 | 2.88726e-05 | 4.02126e-06 | 1(Win) | true |
| simdjson (ondemand) | 2159.51 | 0.0519276 | 928.301ms | 4857 | 4890 | 6066.4 | 2144.93 | 0.0417355 | 2.42533 | 10.6782 | 1.65349 | 0.00196861 | 2.34098e-05 | 3.28411e-06 | 2(Loss) | true |
