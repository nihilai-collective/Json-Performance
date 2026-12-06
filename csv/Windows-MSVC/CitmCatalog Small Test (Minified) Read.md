
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 536.816 | 0.450845 | 584.54ms | 3223 | 640 | 426486 | 5725.78 | 0.051822 | 4.5691 | 1(Win) | true |
| Jsonifier (two-stage) | 493.172 | 0.210204 | 650.837ms | 3223 | 40 | 6865.38 | 6232.5 | 0.013369 | 4.97674 | 2(Loss) | true |
| Glaze | 452.513 | 0.218764 | 708.32ms | 3223 | 80 | 17664.6 | 6792.5 | 0.0736648 | 5.42043 | 3(Loss) | true |
| simdjson (ondemand) | 399.873 | 0.161857 | 796.393ms | 3223 | 30 | 4643.68 | 7686.67 | 0.259516 | 6.15406 | 4(Loss) | true |
