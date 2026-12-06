
----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16488.8 | 0.301861 | 343.574ms | 58581 | 2560 | 267789 | 3388.2 | 0.0707839 | 1(Win) | true |
| simdjson (reflection) | 12053.9 | 0.476999 | 469.675ms | 58581 | 640 | 312807 | 4634.8 | 0.077613 | 2(Loss) | true |
| Glaze | 3896.36 | 0.0714414 | 1482.8ms | 58581 | 4890 | 513103 | 14338.3 | 0.0516609 | 3(Loss) | true |
