
----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13517.8 | 0.204134 | 410.18ms | 56369 | 640 | 42177.3 | 3976.8 | 0.0201126 | 1(Win) | true |
| simdjson (reflection) | 9972.11 | 0.217969 | 550.975ms | 56369 | 2560 | 353455 | 5390.8 | 0.73654 | 2(Loss) | true |
| Glaze | 2889.45 | 0.447196 | 1943.59ms | 56369 | 40 | 276890 | 18604.8 | 0.0114679 | 3(Loss) | true |
