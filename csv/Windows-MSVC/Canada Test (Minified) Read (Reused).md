
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 585.972 | 1.22678 | 6633.71ms | 2251027 | 30 | 6.05985e+10 | 3.66357e+06 | 0.946485 | 4.22514 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 578.576 | 0.776242 | 6685.68ms | 2251027 | 80 | 6.63628e+10 | 3.7104e+06 | 0.435875 | 4.27912 | 1(Tie) | true |
| simdjson (ondemand) | 187.836 | 0.223726 | 8583.81ms | 2251027 | 30 | 1.96135e+10 | 1.14288e+07 | 0.420733 | 13.1807 | 3(Loss) | true |
| Glaze | 169.967 | 1.22621 | 9449.76ms | 2251027 | 30 | 7.19592e+11 | 1.26304e+07 | 0.335046 | 14.5665 | 4(Loss) | true |
