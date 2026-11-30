
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2013.5 | 0.0876577 | 234.53ms | 4857 | 160 | 650.628 | 2300.47 | 0.212277 | 1.21487 | 1(Win) | true |
| Glaze STATISTICAL TIE | 1632.78 | 0.181945 | 291.214ms | 4857 | 4890 | 130276 | 2836.87 | 0.289797 | 1.50044 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1632.15 | 0.230275 | 287.027ms | 4857 | 2560 | 109333 | 2837.97 | 0.228968 | 1.50077 | 2(Tie) | true |
| simdjson (reflection) | 1556.69 | 0.197368 | 305.142ms | 4857 | 30 | 1034.67 | 2975.53 | 0.00112026 | 1.57646 | 4(Loss) | true |
| simdjson (ondemand) | 1303.54 | 0.120517 | 353.693ms | 4857 | 30 | 550.179 | 3553.4 | 0.057255 | 1.88428 | 5(Loss) | true |
