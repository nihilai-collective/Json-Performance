
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1540.1 | 0.38765 | 6004.2ms | 5373214 | 80 | 1.33088e+10 | 3.32724e+06 | 0.356928 | 1(Win) | true |
| Jsonifier STATISTICAL TIE | 1437.67 | 0.650805 | 6201.79ms | 5373214 | 80 | 4.30469e+10 | 3.5643e+06 | 0.26131 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1418.24 | 0.871581 | 6461.3ms | 5373214 | 30 | 2.97515e+10 | 3.61315e+06 | 3.41849 | 2(Tie) | true |
| simdjson (ondemand) | 1331.08 | 0.68966 | 6862.49ms | 5373214 | 80 | 5.63921e+10 | 3.84972e+06 | 0.266034 | 4(Loss) | true |
| Glaze | 1253.51 | 0.821207 | 7144.62ms | 5373214 | 80 | 9.01588e+10 | 4.08796e+06 | 0.0337267 | 5(Loss) | true |
