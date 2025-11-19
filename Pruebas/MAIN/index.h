const char pagina[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>DISPENSADOR DE BEBIDAS</title>
    <style>
    @import url('https://fonts.googleapis.com/css2?family=Secular+One&display=swap');
*{
    padding:0;
    margin: 0;
    color: #000;
    font-family: 'Secular One', sans-serif; 
}
body{
    width: 100vw;
    height: 100vh;
}
.card__container{
    width: 100%;
    height: 100%;
}
.card__container__main{
    display: flex;
    flex-direction: column;
    align-items: center;
    height: 100%;
    width: 100%;
    gap: 20px;
}
.card__container__main__left{
    background-color: hsl(247, 89%, 59%);
    padding: 10px 40px;
    border-bottom-left-radius: 40px;
    border-bottom-right-radius: 40px;
    height: 40%;
}
.card__container__main__left__container{
    display: flex;
    flex-direction: column;
    justify-content: center;
    align-items: center;
    gap: 10px;
    height: fit-content;
}
.card__container__main__left__container__title{
    height: fit-content;
    width: 100%;
    text-align: center;
}
.card__container__main__left__container__title p{
    color: rgb(239, 238, 237);
}
.card__container__main__left__container__circle{
    display: flex;
    flex-direction: column;
    justify-content: center;
    background-image: linear-gradient(rgba(73, 73, 204, 0.849), rgba(46, 46, 175, 0.651),rgba(79, 79, 199, 0.438),rgba(99, 99, 230, 0.288),rgba(228, 228, 233, 0));
    border: 0px solid #000;
    border-radius: 50%;  
    height: 180px;
    width: 180px;
     
}
.card__container__main__left__container__circle h3{
    height: 60px;
    text-align: center;
    color: rgb(255, 255, 255);
    font-size: 60px;
    font-weight: normal;
}
.card__container__main__left__container__circle p{
    text-align: center;
    color: rgb(169, 185, 199);
    font-size: 17px;
    font-weight:lighter;
}
.card__container__main__left__container__subtitle h2{
    color: #fff;
}
.card__container__main__left__container__description{
    text-align: center;
}
.card__container__main__left__container__description p{
    color: #cdcbcb;
    font-weight: lighter;
}
.card__container__main__right{
    width: 100%;
    height: 60%;
    display: flex;
    justify-content: center;
    align-items: center;
}
.card__container__main__right__container{
    display: flex;
    flex-direction: column;
    justify-content: center;
    align-items: center;
    padding: 0px 20px;
    gap: 20px;
}
.card__container__main__right__title{
    width: 100%;
    display: flex;
    height: fit-content;
    justify-content: center;
    align-items: center;
}
.card__container__main__right__list{
    display: flex;
    flex-direction: column;
    height: fit-content;
    width: 100%;
    gap: 15px;
}
.list__1{
    background-color:#fdd8ce;
    height: fit-content;
    display: flex;
    justify-content: space-between;
    padding: 20px;
    border-radius: 10px;
}
.list__1__right{
    display: flex;
    justify-content:center;
    align-items: center;
    gap: 5px;
}
.list__1__right :nth-child(3){
    color: #8d8c8c;
}
.list__1__left{
    height: fit-content;
    width: fit-content;
    display: flex;
    gap: 10px;
}
.list__1__left img{
    height: 25px;
    width: 25px;
}
.list__2{
    background-color:#ffe99c;
    height: fit-content;
    display: flex;
    justify-content: space-between;
    padding: 20px;
    border-radius: 10px;
}
.list__2__right{
    display: flex;
    justify-content:center;
    align-items: center;
    gap: 5px;
}
.list__2__right :nth-child(3){
    color: #8d8c8c;
}
.list__2__left{
    height: fit-content;
    width: fit-content;
    display: flex;
    gap: 10px;
}
.list__2__left img{
    height: 25px;
    width: 25px;
}
.list__3{
    background-color:rgb(190, 237, 144);
    height: fit-content;
    display: flex;
    justify-content: space-between;
    padding: 20px;
    border-radius: 10px;
}
.list__3__right{
    display: flex;
    justify-content:center;
    align-items: center;
    gap: 5px;
}
.list__3__right :nth-child(3){
    color: #8d8c8c;
}
.list__3__left{
    height: fit-content;
    width: fit-content;
    display: flex;
    gap: 10px;
}
.list__3__left img{
    height: 25px;
    width: 25px;
}
.list__4{
    background-color:rgb(132, 154, 227);
    height: fit-content;
    display: flex;
    justify-content: space-between;
    padding: 20px;
    border-radius: 10px;
}
.list__4__right{
    display: flex;
    justify-content:center;
    align-items: center;
    gap: 5px;
}
.list__4__right :nth-child(3){
    color: #8d8c8c;
}
.list__4__left{
    height: fit-content;
    width: fit-content;
    display: flex;
    gap: 10px;
}
.list__4__left img{
    height: 25px;
    width: 25px;
}
.list__5{
    background-color:rgb(132, 227, 198);
    height: fit-content;
    display: flex;
    justify-content: space-between;
    padding: 20px;
    border-radius: 10px;
}
.list__5__right{
    display: flex;
    justify-content:center;
    align-items: center;
    gap: 5px;
}
.list__5__right :nth-child(3){
    color: #8d8c8c;
}
.list__5__left{
    height: fit-content;
    width: fit-content;
    display: flex;
    gap: 10px;
}
.list__5__left img{
    height: 25px;
    width: 25px;
}
.card__container__main__right__buton{
    width: 100%;
    display: flex;
    justify-content: center;
}
button {
    width: 100%;
    height: 100%;
    border-radius: 30px;
    border: 0 solid #000;
    background-color: #303B5A;
}
button p{
    font-size: x-large;
    padding: 10px;
    color: white;
    font-weight: lighter;
}
@media screen and (min-width: 600px) {
    body{
        display: flex;
        justify-content: center;
        align-items: center;
    }
    .card__container{
        border-radius: 20px;
        height: 60%;
        width: 45%;
    }
    .card__container__main{
        display: flex;
        flex-direction: row;
        height: 100%;
        width: 100%;
        gap: 20px;
        border-radius: 15px;
        box-shadow: 0 0 5px 3px #00000059;
    }
    .card__container__main__left{
        background-color: hsl(247, 89%, 59%);
        border-radius: 15px;
        height: 100%;
        width: 50%;
        padding: 0;
        display: flex;
        justify-content: center;
        align-items: center;
    }
    .card__container__main__left__container{
        padding: 20px;
    }
    .card__container__main__right{
        width: 50%;
        height: 100%;
        padding: 0px 20px;
    }
    .card__container__main__right__container{
        width: 100%;
        height: fit-content;        
        padding: 10px 0px;
    }
    .card__container__main__right__title{
        width: 100%;
        display: flex;
        height: fit-content;
    }
    .card__container__main__right__list{
        display: flex;
        flex-direction: column;
        height: fit-content;
        width: 100%;
        gap: 10px;
    }
    .list__1{
        padding: 10px;
    }
    .list__2{
        padding: 10px;
    }
    .list__3{
        padding: 10px;
    }
    .list__4{
        padding: 10px;
    }
    button p{
        font-size: x-large;
        padding: 0px;
        color: white;
        font-weight: lighter;
    }
    button p{
        font-size: x-large;
        padding: 4px;
        color: white;
        font-weight: lighter;
    }
}
    </style>
</head>
<body>

    <div class="card__container">
        <div class="card__container__main">
            <div class="card__container__main__left">
                <div class="card__container__main__left__container">
                    <div class="card__container__main__left__container__title">
                        <p> DISPENSADOR DE BEBIDAS </p>
                    </div>
                    <div class="card__container__main__left__container__circle">
                        <h3><span id="recipienteSalida">%recipienteSalida%</span></h3>
                        <p class="x">Gaseosa escogida</p>
                    </div>
                    <div class="card__container__main__left__container__subtitle">
                        <h2>leopoldo es gay</h2>
                    </div>
                    <div class="card__container__main__left__container__description">
                        <p>Disfuta de una bebida refrescante...</p>
                    </div>
                </div>
            </div>
            <div class="card__container__main__right">
                <div class="card__container__main__right__container">
                    <div class="card__container__main__right__title">
                        <h2>Sensores</h2>
                    </div>
                    <div class="card__container__main__right__list">
                        <div class="list__1">
                                    <div class="list__1__left">
                                        <img src="data:image/png;base64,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" alt="Vaso">
                                        <p>Vaso</p>
                                    </div>   
                                    <div class="list__1__right">
                                        <span id="permisoVaso">%permisoVaso%</span><br>
                                    </div>
                            </div>
                            <div class="list__2">
                                <div class="list__2__left">
                                    <img src="data:image/png;base64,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" alt="cerebro">
                                    <p>Tamaño</p>
                                </div>   
                                <div class="list__2__right">
                                    <p><span id="vasoSel">%vasoSel%</span><br></p>
                                    <p>/</p>
                                    <p>Onz</p>
                                </div>
                            </div>
                            <div class="list__3">
                                <div class="list__3__left">
                                    <img src="data:image/png;base64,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" alt="">
                                    <p>Caudal</p>
                                </div>   
                                <div class="list__3__right">
                                    <p><span id="litros">%litros%</span><br></p>
                                    <p> / </p>
                                    <p>Litros</p>
                                </div>
                            </div>
                            <div class="list__4">
                                <div class="list__4__left">
                                    <img src="temperatura.png" alt="temperatura">
                                    <p>Peso</p>
                                </div>    
                                <div class="list__4__right">
                                    <p><span id="pesoBascula">%pesoBascula%</span></p>
                                    <p> / </p>
                                    <p>Kg</p>
                                </div>
                            </div>
                            <div class="list__5">
                                <div class="list__5__left">
                                    <img src="img/temperatura.png" alt="ojo">
                                    <p>Nivel</p>
                                </div>   
                                <div class="list__5__right">
                                    <p><span id="nivelUltra">%nivelUltra%</span></p>
                                    <p> / </p>
                                    <p>Litros</p>
                                </div>
                            </div>
                    </div>
                    <div class="card__container__main__right__buton">
                        <button>
                            <p>Actualizar</p>
                        </button>
                    </div>
                </div> 
            </div>
        </div>
    </div>
<script>
function actualizarDatos() {
    fetch("/data")
        .then(resp => resp.json())
        .then(data => {
            document.getElementById("recipienteSalida").innerText = data.recipienteSalida;
            document.getElementById("litros").innerText = data.litros;
            document.getElementById("vasoSel").innerText = data.vasoSel;
            document.getElementById("pesoBascula").innerText = data.pesoBascula;
            document.getElementById("permisoVaso").innerText = data.permisoVaso;
            document.getElementById("nivelUltra").innerText = data.nivelUltra;
        });
}

setInterval(actualizarDatos, 300); // cada 300 ms
</script>
</body>
</html>
)rawliteral";
