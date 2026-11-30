
----
### Instruments Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 689.507 | 0.144401 | 8149.58ms | 108313 | 30 | 1.40393e+06 | 149810 | 0.0597287 | 7.3151 | 35.8003 | 7.06802 | 0.00954271 | 3.66223e-05 | 2.55433e-05 | 1(Win) | true |
| simdjson (ondemand) | 250.288 | 0.029597 | 5374.51ms | 108313 | 640 | 9.54896e+06 | 412706 | 0.095984 | 20.1976 | 89.8428 | 18.2416 | 0.0849845 | 9.23106e-05 | 6.76425e-05 | 2(Loss) | true |
