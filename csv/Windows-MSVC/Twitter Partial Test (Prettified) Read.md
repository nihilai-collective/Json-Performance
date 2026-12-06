
----
### Twitter Partial Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 8418.42 | 0.269711 | 7428.55ms | 631514 | 320 | 1.19138e+07 | 71540.6 | 0.0584989 | 0.293928 | 1(Win) | true |
| Jsonifier (two-stage) | 7921.3 | 0.680912 | 7514.54ms | 631514 | 320 | 8.57641e+07 | 76030.3 | 0.597728 | 0.312382 | 2(Loss) | true |
| simdjson (ondemand) | 3811.52 | 0.349508 | 8216.34ms | 631514 | 80 | 2.43991e+07 | 158010 | 0.290379 | 0.649419 | 3(Loss) | true |
| Glaze | 3220.78 | 0.180162 | 9670.75ms | 631514 | 320 | 3.63178e+07 | 186992 | 0.7153 | 0.768566 | 4(Loss) | true |
