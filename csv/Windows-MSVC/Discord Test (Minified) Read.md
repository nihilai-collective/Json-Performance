
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1237.55 | 0.269167 | 4402.26ms | 56369 | 640 | 8.74939e+06 | 43438.8 | 0.274846 | 1.9993 | 1(Win) | true |
| Jsonifier (two-stage) | 918.052 | 0.862327 | 5875.63ms | 56369 | 80 | 2.03977e+07 | 58556.2 | 0.517123 | 2.69507 | 2(Loss) | true |
| Glaze | 876.465 | 0.233401 | 6061.06ms | 56369 | 2560 | 5.24636e+07 | 61334.6 | 0.301255 | 2.82326 | 3(Loss) | true |
| simdjson (ondemand) | 720.953 | 0.300784 | 7515.06ms | 56369 | 640 | 3.21926e+07 | 74564.7 | 0.653271 | 3.43245 | 4(Loss) | true |
