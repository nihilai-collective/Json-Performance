
----
### Google Maps Response Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2394.91 | 0.997618 | 425.679ms | 9378 | 160 | 222070 | 3734.4 | 0.69025 | 1(Win) | true |
| Jsonifier | 2197.22 | 3.37614 | 409.954ms | 9378 | 30 | 566547 | 4070.4 | 0.209205 | 2(Loss) | true |
| simdjson (reflection) | 2035.51 | 0.332186 | 489.993ms | 9378 | 4890 | 1.04171e+06 | 4393.78 | 0.209478 | 3(Loss) | true |
| Glaze | 1793.88 | 0.36509 | 654.747ms | 9378 | 80 | 26504.7 | 4985.6 | 0.128205 | 4(Loss) | true |
| simdjson (ondemand) | 1539.13 | 0.270716 | 643.511ms | 9378 | 1280 | 316745 | 5810.8 | 1.05571 | 5(Loss) | true |
