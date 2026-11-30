
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (ondemand) STATISTICAL TIE | 1449.44 | 0.246441 | 255.127ms | 3808 | 4890 | 186437 | 2505.52 | 0.327457 | 1.68658 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1441.82 | 0.180143 | 257.434ms | 3808 | 160 | 3294.03 | 2518.75 | 0.0991572 | 1.69084 | 1(Tie) | true |
| Jsonifier (two-stage) | 1365.98 | 0.347617 | 269.314ms | 3808 | 1280 | 109324 | 2658.59 | 0.454599 | 1.79062 | 3(Loss) | true |
| Glaze | 1271.18 | 0.570798 | 286.729ms | 3808 | 320 | 85093.7 | 2856.88 | 0.0655881 | 1.92482 | 4(Loss) | true |
