
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1484.41 | 0.552675 | 291.645ms | 4390 | 1280 | 311008 | 2820.4 | 0.255936 | 1(Win) | true |
| Jsonifier (two-stage) | 1287.72 | 1.51123 | 357.199ms | 4390 | 80 | 193124 | 3251.2 | 0.197239 | 2(Loss) | true |
| simdjson (reflection) | 1055.1 | 0.965886 | 456.08ms | 4390 | 30 | 44067.3 | 3968 | 0 | 3(Loss) | true |
| Glaze | 949.055 | 0.243198 | 437.584ms | 4390 | 4890 | 562827 | 4411.37 | 1.16134 | 4(Loss) | true |
| simdjson (ondemand) | 692.119 | 0.411938 | 622.148ms | 4390 | 1280 | 794770 | 6049 | 2.77627 | 5(Loss) | true |
