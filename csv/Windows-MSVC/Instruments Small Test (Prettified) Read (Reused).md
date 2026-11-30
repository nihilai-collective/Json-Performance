
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1763.81 | 0.0685291 | 454.225ms | 7932 | 160 | 1382.08 | 4288.75 | 0.0291375 | 1.39186 | 1(Win) | true |
| Jsonifier (two-stage) | 1702.18 | 0.336709 | 471.405ms | 7932 | 2560 | 573196 | 4444.02 | 0.141317 | 1.4443 | 2(Loss) | true |
| simdjson (ondemand) | 1400.19 | 0.0808326 | 611.398ms | 7932 | 40 | 762.821 | 5402.5 | 0.138632 | 1.7625 | 3(Loss) | true |
| Glaze | 1245.53 | 0.13521 | 633.342ms | 7932 | 30 | 2022.99 | 6073.33 | 0.0549149 | 1.98267 | 4(Loss) | true |
