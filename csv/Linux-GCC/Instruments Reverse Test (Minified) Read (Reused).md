
----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 673.907 | 0.0239504 | 8277.66ms | 108313 | 1280 | 1.72503e+06 | 153278 | 0.011242 | 7.51925 | 35.9474 | 7.06071 | 0.00985705 | 1.32573e-05 | 7.22011e-06 | 1(Win) | true |
| simdjson (ondemand) | 247.597 | 0.139376 | 5417.24ms | 108313 | 40 | 1.3524e+07 | 417192 | 0.0468829 | 20.4716 | 89.8092 | 18.2424 | 0.0880647 | 7.36292e-05 | 5.74723e-05 | 2(Loss) | true |
