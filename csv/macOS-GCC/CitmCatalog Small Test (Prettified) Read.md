
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1729.35 | 0.621615 | 322.18ms | 5839 | 640 | 256410 | 3220 | 0.0994777 | 1(Win) | true |
| Jsonifier (two-stage) | 1616.03 | 0.650401 | 342.006ms | 5839 | 2560 | 1.28583e+06 | 3445.8 | 0.110401 | 2(Loss) | true |
| simdjson (ondemand) | 1392.13 | 0.245718 | 422.839ms | 5839 | 160 | 15456.6 | 4000 | 0.318979 | 3(Loss) | true |
| Glaze STATISTICAL TIE | 1328.49 | 0.44012 | 443.813ms | 5839 | 640 | 217812 | 4191.6 | 0.392796 | 4(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1316.31 | 0.492192 | 437.562ms | 5839 | 4890 | 2.12001e+06 | 4230.39 | 1.91317 | 4(Tie) | true |
