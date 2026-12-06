
----
### Google Maps Response Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2365.06 | 0.0271763 | 1203.63ms | 11812 | 4890 | 8193.21 | 4763.01 | 0.0429427 | 2.16738 | 10.2563 | 1.82069 | 0.00287585 | 1.51487e-05 | 1.33309e-06 | 1(Win) | true |
| simdjson (ondemand) | 2086.37 | 0.0657705 | 1272ms | 11812 | 320 | 4035.31 | 5399.23 | 0.213808 | 2.4864 | 11.2925 | 1.79733 | 0.00394038 | 1.69319e-05 | 3.4393e-06 | 2(Loss) | true |
