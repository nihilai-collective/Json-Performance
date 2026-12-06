
----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 797.665 | 0.905258 | 161.541ms | 1313 | 1280 | 258490 | 1569.8 | 5.4123 | -(Win) | false |
| simdjson (reflection) | 282.011 | 0.206816 | 468.596ms | 1313 | 4890 | 412359 | 4440.16 | 0.651996 | 2(Loss) | true |
| Glaze | 173.472 | 0.333476 | 752.783ms | 1313 | 2560 | 1.48334e+06 | 7218.3 | 0.561438 | 3(Loss) | true |
