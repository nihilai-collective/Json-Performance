
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2500.23 | 0.325677 | 282.011ms | 5839 | 4890 | 257277 | 2227.2 | 0.469145 | 1(Win) | true |
| Jsonifier (two-stage) | 2259.21 | 1.15334 | 303.626ms | 5839 | 320 | 258599 | 2464.8 | 0.423729 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1702.96 | 0.312703 | 383.186ms | 5839 | 2560 | 267654 | 3269.9 | 0.192296 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1694.05 | 0.305822 | 385.391ms | 5839 | 2560 | 258703 | 3287.1 | 1.52487 | 3(Tie) | true |
| simdjson (reflection) | 1611.26 | 1.07151 | 383.709ms | 5839 | 320 | 438824 | 3456 | 0.465116 | 5(Loss) | true |
