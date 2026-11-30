
----
### Instruments Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1638.89 | 0.0333618 | 7203.33ms | 108313 | 1280 | 565940 | 63027.6 | 0.0377048 | 3.07956 | 14.0019 | 2.64477 | 0.00336723 | 1.09852e-05 | 5.7631e-06 | 1(Win) | true |
| simdjson (ondemand) | 1557.95 | 0.0290478 | 7597.29ms | 108313 | 2560 | 949558 | 66302.2 | 0.0514046 | 3.24424 | 15.6826 | 2.27135 | 0.00539153 | 1.73145e-05 | 1.04407e-05 | 2(Loss) | true |
