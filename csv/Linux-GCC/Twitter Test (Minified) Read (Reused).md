
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2529.89 | 0.10129 | 6089.07ms | 264040 | 2560 | 2.60202e+07 | 99533.4 | 0.29589 | 1.9871 | 8.08364 | 1.40937 | 0.00335976 | 2.36662e-05 | 1.0779e-05 | 1(Win) | true |
| simdjson (ondemand) | 2005.09 | 0.0992467 | 7460.98ms | 264040 | 640 | 9.9422e+06 | 125584 | 0.0609873 | 2.51186 | 9.28838 | 1.51588 | 0.0102158 | 1.51078e-05 | 7.37341e-06 | 2(Loss) | true |
