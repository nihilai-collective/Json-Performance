
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 7516.33 | 0.0950476 | 6171.59ms | 1834197 | 640 | 3.13143e+07 | 232723 | 0.167384 | 0.682814 | 2.9649 | 0.213712 | 0.00625335 | 0.0377116 | 1.16451e-06 | 1(Win) | true |
| simdjson (stage-1) | 7220.69 | 0.13723 | 6362.69ms | 1834197 | 40 | 4.42069e+06 | 242252 | 0.131475 | 0.708507 | 3.30201 | 0.160353 | 0.00414601 | 0.0375282 | 3.21667e-06 | 2(Loss) | true |
