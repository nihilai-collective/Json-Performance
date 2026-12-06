
----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6977.36 | 0.0297482 | 9441.51ms | 631514 | 4890 | 3.22413e+06 | 86316.1 | 0.17824 | 0.723051 | 3.67644 | 0.555031 | 0.000881842 | 4.7411e-06 | 2.2428e-06 | 1(Win) | true |
| simdjson (ondemand) | 5661.71 | 0.07471 | 5853.85ms | 631514 | 640 | 4.04212e+06 | 106374 | 0.42932 | 0.905584 | 4.55074 | 0.633446 | 0.00137104 | 3.19025e-05 | 1.943e-05 | 2(Loss) | true |
