
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1942.11 | 2.69737 | 46.826ms | 905 | 2560 | 367849 | 444.4 | 0.497512 | 1(Win) | true |
| Glaze | 1426.5 | 1.17922 | 59.7299ms | 905 | 4890 | 248917 | 605.029 | 1.07401 | 2(Loss) | true |
| simdjson (reflection) | 1013.95 | 1.68283 | 88.9129ms | 905 | 640 | 131318 | 851.2 | 1.33333 | 3(Loss) | true |
| simdjson (ondemand) | 421.959 | 0.403419 | 210.142ms | 905 | 1280 | 87152.5 | 2045.4 | 1.51194 | 4(Loss) | true |
