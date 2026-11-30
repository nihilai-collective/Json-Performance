
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1430.9 | 0.142248 | 448.594ms | 6701 | 4890 | 197360 | 4466.11 | 0.108747 | 2.11495 | 1(Win) | true |
| Jsonifier (two-stage) | 1384.74 | 0.221768 | 473.453ms | 6701 | 80 | 8379.75 | 4615 | 0.16225 | 2.18649 | 2(Loss) | true |
| Glaze | 1194.88 | 0.16775 | 543.544ms | 6701 | 640 | 51515 | 5348.28 | 0.231332 | 2.53266 | 3(Loss) | true |
| simdjson (ondemand) | 1024.05 | 0.0572566 | 628.095ms | 6701 | 4890 | 62430.9 | 6240.51 | 0.0643764 | 2.95663 | 4(Loss) | true |
