
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3420.25 | 0.113109 | 10067.2ms | 699405 | 320 | 1.55698e+07 | 195016 | 0.0708717 | 1(Win) | true |
| Glaze | 2524.02 | 0.0604247 | 6766.78ms | 699405 | 640 | 1.63185e+07 | 264262 | 0.00830663 | 2(Loss) | true |
| simdjson (ondemand) | 1632.55 | 0.0609536 | 5660.98ms | 767297 | 640 | 4.77722e+07 | 448227 | 0.436939 | 3(Loss) | true |
