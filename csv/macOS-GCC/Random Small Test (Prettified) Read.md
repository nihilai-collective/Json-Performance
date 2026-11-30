
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1388.59 | 0.18678 | 580.167ms | 8051 | 4890 | 521586 | 5529.39 | 2.82647 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1375.2 | 0.590934 | 575.691ms | 8051 | 640 | 696665 | 5583.2 | 0.605449 | 1(Tie) | true |
| simdjson (reflection) | 1232.56 | 1.88308 | 665.389ms | 8051 | 30 | 412801 | 6229.33 | 1.61725 | 3(Loss) | true |
| Glaze | 957.97 | 0.53443 | 813.319ms | 8051 | 2560 | 4.69697e+06 | 8014.9 | 0.780857 | 4(Loss) | true |
| simdjson (ondemand) | 876.988 | 0.475025 | 816.242ms | 8051 | 1280 | 2.21389e+06 | 8755 | 0.502801 | 5(Loss) | true |
