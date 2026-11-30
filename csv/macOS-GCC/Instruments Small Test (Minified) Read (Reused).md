
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2400.12 | 1.59947 | 191.399ms | 4669 | 320 | 281763 | 1855.2 | 0.129199 | 1(Win) | true |
| Jsonifier (two-stage) | 1835.71 | 3.31576 | 283.663ms | 4669 | 40 | 258741 | 2425.6 | 1.98276 | 2(Loss) | true |
| Glaze | 1353.49 | 1.54537 | 342.15ms | 4669 | 2560 | 6.61673e+06 | 3289.8 | 0.207128 | 3(Loss) | true |
| simdjson (reflection) | 1304.42 | 0.370743 | 358.757ms | 4669 | 4890 | 783188 | 3413.54 | 1.63551 | 4(Loss) | true |
| simdjson (ondemand) | 967.874 | 1.17978 | 450.412ms | 4669 | 2560 | 7.5414e+06 | 4600.5 | 1.33706 | 5(Loss) | true |
