
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 1743.5 | 0.508038 | 5200.85ms | 5373214 | 80 | 1.78364e+10 | 2.93909e+06 | 0.396759 | 1.74304 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1739.37 | 0.392708 | 5210.24ms | 5373214 | 80 | 1.07082e+10 | 2.94607e+06 | 0.167665 | 1.74726 | 1(Tie) | true |
| simdjson (ondemand) | 1114.48 | 0.173545 | 7652.47ms | 5373214 | 80 | 5.09372e+09 | 4.59791e+06 | 0.184418 | 2.72706 | 3(Loss) | true |
| Glaze | 975.533 | 0.468789 | 8628.06ms | 5373214 | 30 | 1.81912e+10 | 5.25282e+06 | 0.287777 | 3.11542 | 4(Loss) | true |
