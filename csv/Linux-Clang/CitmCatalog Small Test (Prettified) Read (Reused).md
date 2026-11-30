
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2883.37 | 0.460142 | 213.771ms | 5839 | 4890 | 386161 | 1931.25 | 0.402892 | 0.845189 | 1(Win) | true |
| Jsonifier | 2846.23 | 0.212955 | 217.737ms | 5839 | 4890 | 84882.9 | 1956.45 | 0.202558 | 0.857453 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1905.72 | 0.36395 | 314.294ms | 5839 | 1280 | 144761 | 2922 | 0.15638 | 1.28679 | 3(Tie) | true |
| simdjson (ondemand) STATISTICAL TIE | 1901.47 | 0.125535 | 315.881ms | 5839 | 160 | 2162.45 | 2928.53 | 0.131852 | 1.28922 | 3(Tie) | true |
