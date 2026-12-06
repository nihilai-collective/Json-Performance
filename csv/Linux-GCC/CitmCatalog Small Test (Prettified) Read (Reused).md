
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3201.44 | 0.104453 | 192.447ms | 5839 | 40 | 132.035 | 1739.38 | 0.012934 | 0.761517 | 1(Win) | true |
| Jsonifier | 3059.87 | 0.0808093 | 212.399ms | 5839 | 80 | 173.015 | 1819.85 | 0.104295 | 0.797866 | 2(Loss) | true |
| simdjson (ondemand) | 2584.01 | 0.053252 | 235.171ms | 5839 | 80 | 105.354 | 2154.99 | 0.124866 | 0.946211 | 3(Loss) | true |
| simdjson (reflection) | 2387.18 | 0.277039 | 256.445ms | 5839 | 2560 | 106913 | 2332.68 | 0.150805 | 1.02508 | 4(Loss) | true |
| Glaze | 2086.62 | 0.0734941 | 280.766ms | 5839 | 30 | 115.402 | 2668.67 | 0.00124908 | 1.17433 | 5(Loss) | true |
