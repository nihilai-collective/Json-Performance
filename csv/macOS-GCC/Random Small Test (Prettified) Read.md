
----
### Random Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1746.75 | 0.18687 | 446.209ms | 8051 | 4890 | 329933 | 4395.61 | 0.231309 | 1(Win) | true |
| Jsonifier (two-stage) | 1614.29 | 0.249668 | 482.181ms | 8051 | 2560 | 360996 | 4756.3 | 0.195149 | 2(Loss) | true |
| simdjson (reflection) | 1341.47 | 0.390233 | 579.636ms | 8051 | 640 | 319276 | 5723.6 | 0.895501 | 3(Loss) | true |
| Glaze | 1238.25 | 0.152919 | 628.664ms | 8051 | 2560 | 230168 | 6200.7 | 0.11759 | 4(Loss) | true |
| simdjson (ondemand) | 1132.97 | 0.161649 | 695.623ms | 8051 | 2560 | 307218 | 6776.9 | 0.00737746 | 5(Loss) | true |
