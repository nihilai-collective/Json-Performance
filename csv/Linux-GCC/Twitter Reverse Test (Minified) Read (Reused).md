
----
### Twitter Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 772.693 | 0.0428904 | 8897.16ms | 264040 | 1280 | 2.50067e+07 | 325884 | 0.00332496 | 6.54042 | 26.0485 | 4.73084 | 0.0202321 | 7.62876e-05 | 4.47701e-05 | 1(Win) | true |
| simdjson (ondemand) | 318.512 | 0.143837 | 5139.67ms | 264040 | 160 | 2.06895e+08 | 790577 | 0.0731019 | 15.8324 | 62.8905 | 12.7491 | 0.0863785 | 0.000159185 | 0.000115726 | 2(Loss) | true |
