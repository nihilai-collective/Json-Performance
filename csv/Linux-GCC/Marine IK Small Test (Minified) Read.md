
----
### Marine IK Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 961.449 | 0.0279722 | 1181.76ms | 4604 | 4890 | 7979.59 | 4566.77 | 0.193409 | 5.40587 | 21.9023 | 4.22676 | 0.00283598 | 6.13852e-05 | 1.74117e-05 | 1(Win) | true |
| simdjson (ondemand) | 718.341 | 0.0997735 | 1336.86ms | 4604 | 30 | 1115.73 | 6112.3 | 0.0179997 | 7.22239 | 28.5509 | 5.29735 | 0.00595859 | 0.000195482 | 0.000166522 | 2(Loss) | true |
