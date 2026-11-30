
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5597.87 | 0.419562 | 6030.81ms | 631514 | 80 | 1.63006e+07 | 107587 | 0.175794 | 1(Win) | true |
| Jsonifier | 5414.13 | 0.146107 | 5948.52ms | 631514 | 160 | 4.22641e+06 | 111238 | 3.36604 | 2(Loss) | true |
| simdjson (reflection) | 4838.6 | 0.156599 | 6651.02ms | 631514 | 320 | 1.21578e+07 | 124470 | 0.130304 | 3(Loss) | true |
| simdjson (ondemand) | 4671.28 | 0.325391 | 7590.56ms | 631514 | 40 | 7.03987e+06 | 128928 | 0.42345 | 4(Loss) | true |
| Glaze | 3049.84 | 0.332267 | 5546.35ms | 631514 | 80 | 3.4441e+07 | 197472 | 0.377761 | 5(Loss) | true |
