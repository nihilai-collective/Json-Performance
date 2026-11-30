
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1460.35 | 0.867147 | 6151.91ms | 5373214 | 40 | 3.7034e+10 | 3.50895e+06 | 0.713298 | 1(Win) | true |
| Jsonifier (two-stage) | 1314.6 | 0.617251 | 6807.56ms | 5373214 | 80 | 4.63123e+10 | 3.898e+06 | 2.06955 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1106.86 | 0.759913 | 8119.76ms | 5373214 | 30 | 3.71304e+10 | 4.62957e+06 | 2.46802 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1090.06 | 0.543404 | 8108.7ms | 5373214 | 80 | 5.22044e+10 | 4.70095e+06 | 0.593126 | 3(Tie) | true |
