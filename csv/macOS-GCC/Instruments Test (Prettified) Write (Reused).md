
----
### Instruments Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17318.3 | 1.1335 | 1184.2ms | 213963 | 160 | 2.85387e+06 | 11782.4 | 0.381679 | 1(Win) | true |
| Glaze | 2349.18 | 0.367709 | 9058.58ms | 213963 | 1280 | 1.30576e+08 | 86860.6 | 0.556379 | 2(Loss) | true |
| simdjson (reflection) | 315.593 | 0.573865 | 8225ms | 213963 | 320 | 4.40546e+09 | 646563 | 1.35694 | 3(Loss) | true |
