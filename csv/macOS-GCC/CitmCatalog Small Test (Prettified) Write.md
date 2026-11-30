
----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15181.7 | 1.63478 | 46.399ms | 6938 | 4890 | 248231 | 435.828 | 0.67642 | 1(Win) | true |
| Glaze | 2438.93 | 0.319186 | 275.286ms | 6960 | 4890 | 368990 | 2721.51 | 0.183198 | 2(Loss) | true |
| simdjson (reflection) | 313.666 | 0.325334 | 2178.05ms | 6938 | 640 | 3.0142e+06 | 21094.4 | 0.715415 | 3(Loss) | true |
