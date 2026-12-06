
----
### Apache Builds Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 26185.4 | 0.135693 | 350.115ms | 94653 | 4890 | 106997 | 3447.26 | 0.327059 | 0.0938206 | 1(Win) | true |
| simdjson (reflection) | 15080.4 | 0.162491 | 601.553ms | 94653 | 2560 | 242183 | 5985.8 | 0.234081 | 0.163472 | 2(Loss) | true |
| Glaze | 6401.98 | 0.0794426 | 1418.07ms | 94653 | 4890 | 613559 | 14100 | 0.146041 | 0.386022 | 3(Loss) | true |
