
----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15642.6 | 1.31706 | 46.945ms | 9249 | 4890 | 269707 | 563.881 | 2.46785 | 1(Win) | true |
| Glaze | 2084.64 | 0.675956 | 410.179ms | 9249 | 2560 | 2.09413e+06 | 4231.2 | 0.731982 | 2(Loss) | true |
| simdjson (reflection) | 324.882 | 0.285477 | 2773.45ms | 9249 | 640 | 3.84468e+06 | 27150 | 0.908361 | 3(Loss) | true |
