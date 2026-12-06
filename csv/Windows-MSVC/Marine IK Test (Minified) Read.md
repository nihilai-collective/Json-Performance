
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 579.333 | 0.454338 | 9368.73ms | 1834197 | 160 | 3.01102e+10 | 3.01938e+06 | 2.73064 | 4.27348 | -(Win) | false |
| Jsonifier (two-stage) | 529.918 | 0.318728 | 5017.29ms | 1834197 | 30 | 3.32074e+09 | 3.30094e+06 | 1.53417 | 4.67201 | 2(Loss) | true |
| simdjson (ondemand) | 192.701 | 0.778082 | 6209.43ms | 1834197 | 40 | 1.99542e+11 | 9.0774e+06 | 0.130017 | 12.8477 | 3(Loss) | true |
| Glaze | 171.053 | 1.06533 | 7140.55ms | 1834197 | 30 | 3.56053e+11 | 1.02262e+07 | 1.39062 | 14.4738 | 4(Loss) | true |
