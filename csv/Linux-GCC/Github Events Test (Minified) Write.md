
----
### Github Events Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12197.2 | 0.371643 | 459.214ms | 58581 | 1280 | 370898 | 4580.32 | 0.0206769 | 0.201731 | 1(Win) | true |
| simdjson (reflection) | 10725.3 | 0.0610525 | 520.956ms | 58581 | 30 | 303.403 | 5208.9 | 0.204359 | 0.229664 | 2(Loss) | true |
| Glaze | 6389.77 | 0.345904 | 876.65ms | 58581 | 640 | 585375 | 8743.23 | 0.597454 | 0.386255 | 3(Loss) | true |
