
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1184.54 | 0.177261 | 556.024ms | 6701 | 80 | 7316.46 | 5395 | 0.0463177 | 2.076 | 1(Win) | true |
| Jsonifier (two-stage) | 1129.08 | 0.288515 | 575.305ms | 6701 | 30 | 8000 | 5660 | 0.117647 | 2.17449 | 2(Loss) | true |
| Glaze | 1020.31 | 0.162088 | 681.33ms | 6701 | 30 | 3091.95 | 6263.33 | 0.634585 | 2.41091 | 3(Loss) | true |
| simdjson (ondemand) | 845.961 | 0.473676 | 760.009ms | 6701 | 640 | 819450 | 7554.22 | 0.0764716 | 2.91371 | 4(Loss) | true |
