
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2844.21 | 0.429597 | 286.206ms | 7932 | 4890 | 638368 | 2659.63 | 3.33556 | 1(Win) | true |
| Jsonifier (two-stage) | 2464.34 | 0.761457 | 332.488ms | 7932 | 320 | 174825 | 3069.6 | 0.0782473 | 2(Loss) | true |
| Glaze | 2079.09 | 1.08664 | 418.949ms | 7932 | 160 | 250098 | 3638.4 | 0.263158 | 3(Loss) | true |
| simdjson (ondemand) | 1839.63 | 0.935452 | 471.038ms | 7932 | 80 | 118369 | 4112 | 0.234009 | 4(Loss) | true |
| simdjson (reflection) | 1636.5 | 0.646957 | 420.358ms | 7932 | 320 | 286178 | 4622.4 | 0.95989 | 5(Loss) | true |
