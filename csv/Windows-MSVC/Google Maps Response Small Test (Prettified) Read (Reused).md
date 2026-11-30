
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1964.54 | 0.175648 | 524.029ms | 9378 | 40 | 2557.69 | 4552.5 | 0.128299 | 1.25148 | 1(Win) | true |
| Jsonifier (two-stage) | 1871.04 | 0.210404 | 545.332ms | 9378 | 30 | 3034.48 | 4780 | 0.208768 | 1.31562 | 2(Loss) | true |
| Glaze | 1415.03 | 0.245041 | 699.166ms | 9378 | 2560 | 614051 | 6320.39 | 0.0086518 | 1.74118 | 3(Loss) | true |
| simdjson (ondemand) | 1136.36 | 0.207639 | 858.759ms | 9378 | 4890 | 1.30592e+06 | 7870.37 | 0.781528 | 2.17014 | 4(Loss) | true |
