
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2569.62 | 0.512156 | 308.5ms | 7932 | 4890 | 1.11159e+06 | 2943.84 | 1.1337 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2530.96 | 0.585684 | 348.721ms | 7932 | 80 | 24513.8 | 2988.8 | 0.426439 | 1(Tie) | true |
| simdjson (reflection) | 1890.13 | 1.82691 | 434.891ms | 7932 | 30 | 160375 | 4002.13 | 0 | 3(Loss) | true |
| Glaze | 1620.17 | 0.293175 | 450.692ms | 7932 | 4890 | 916237 | 4668.99 | 1.35242 | 4(Loss) | true |
| simdjson (ondemand) | 1468.13 | 0.833494 | 501.107ms | 7932 | 2560 | 4.7215e+06 | 5152.5 | 1.07327 | 5(Loss) | true |
