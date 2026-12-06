
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1371.14 | 0.686928 | 6797.77ms | 5373214 | 80 | 5.27254e+10 | 3.73726e+06 | 0.0804712 | 1.80565 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE DID NOT CONVERGE | 1350.04 | 1.23906 | 6764.3ms | 5373214 | 40 | 8.84749e+10 | 3.79566e+06 | 2.75046 | 1.83386 | -(Tie) | false |
| simdjson (ondemand) | 457.751 | 0.27472 | 8365.31ms | 5373214 | 30 | 2.83734e+10 | 1.11945e+07 | 1.83684 | 5.40869 | 3(Loss) | true |
| Glaze | 387.631 | 1.01717 | 9622.3ms | 5373214 | 30 | 5.42421e+11 | 1.32195e+07 | 0.0692435 | 6.38707 | 4(Loss) | true |
