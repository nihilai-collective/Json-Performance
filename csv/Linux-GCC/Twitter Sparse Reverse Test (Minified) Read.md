
----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6166.21 | 0.0410987 | 7951.63ms | 466906 | 640 | 563714 | 72212.3 | 0.293518 | 0.824618 | 4.37632 | 0.715459 | 0.00115786 | 1.60967e-06 | 6.79339e-07 | 1(Win) | true |
| simdjson (ondemand) | 4458.52 | 0.0237762 | 5483.09ms | 466906 | 2560 | 1.44346e+06 | 99870.8 | 0.125611 | 1.13583 | 5.77925 | 0.852763 | 0.00198811 | 3.86437e-06 | 2.06563e-06 | 2(Loss) | true |
